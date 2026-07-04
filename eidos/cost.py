"""Static cost analysis — the second enforced consequence axis (after trust).

Computes a conservative upper bound on the cost any single execution of a
program may incur, and rejects programs whose worst case exceeds the declared
budget. Runs only when a `budget` is declared; otherwise cost is purely
representational and this pass never runs.

Cost composition mirrors control flow: sequences sum, branches take the max
(only one runs), an effect costs its capability's cost, a function call costs
its body, and recursion costs ∞ (an effectful recursive call cannot be
bounded). Because branches take `max` here but the runtime takes one actual
branch, runtime actual cost is always ≤ this static bound.
"""
import dataclasses
import math

from . import ast
from .builtins import BUILTINS
from .errors import EidosTypeError

INF = math.inf


class CostAnalyzer:
    def __init__(self, costs: dict, budget: int, sinks: set | None = None):
        self.costs = costs          # capability name -> cost (default 1)
        self.budget = budget
        self.sinks = sinks or set()  # granted capability names (effects)
        self.functions: dict[str, ast.FnDef] = {}
        self._assumptions: dict[str, float] = {}  # in-flight recursion cost
        self._locals: set = set()  # names bound in scope (params + lets)

    def check(self, body: list) -> None:
        for node in body:
            if isinstance(node, ast.FnDef):
                self.functions[node.name] = node
        # Top-level bindings (a `let` may hold a function value) shadow function
        # names, so a call to such a name is an indirect call (see below).
        self._locals = self._let_names(body)
        total = self._seq(body)
        if total > self.budget:
            raise EidosTypeError(
                f"cost budget exceeded: worst-case cost {self._fmt(total)} "
                f"exceeds budget {self.budget}"
            )

    @staticmethod
    def _fmt(c) -> str:
        return "unbounded" if c == INF else str(c)

    def _seq(self, body: list):
        return sum(self._cost(n) for n in body)

    def _cost(self, node):
        handler = getattr(self, f"_cost_{type(node).__name__}", None)
        if handler is not None:
            return handler(node)
        # Default: pure composite — sum cost over all child nodes. Robust
        # against new leaf/composite node types (a missed node can only be a
        # sink-free expression, which costs 0 under this sum).
        return self._children_cost(node)

    def _children_cost(self, node):
        total = 0
        for f in dataclasses.fields(node):
            total += self._value_cost(getattr(node, f.name))
        return total

    def _value_cost(self, v):
        if isinstance(v, ast.Node):
            return self._cost(v)
        if isinstance(v, (list, tuple)):
            return sum(self._value_cost(x) for x in v)
        return 0

    # --- control flow and effects (explicit; everything else sums) -----

    def _cost_FnDef(self, node):
        return 0  # a definition performs nothing; cost is charged at the call

    def _cost_TypeDef(self, node):
        return 0

    def _cost_SinkCall(self, node):
        args_cost = self._value_cost(node.args)
        if node.name in BUILTINS:
            return args_cost  # builtins are pure -> zero intrinsic cost
        # Resolve names env-first, exactly like the checker: a local binding
        # (parameter or `let`) holding a function value shadows any same-named
        # top-level function. An indirect call's target cannot be resolved
        # statically here, so its cost is unbounded (sound but conservative).
        # Resolving it to the unrelated same-named top-level function instead
        # would UNDERCOUNT and break the static-bound guarantee.
        if node.name in self._locals:
            return INF
        if node.name in self.functions:
            return args_cost + self._call_cost(node.name)
        if node.name in self.sinks:
            # An effect: its capability cost (default 1) plus evaluating its args.
            return args_cost + self.costs.get(node.name, 1)
        # An indirect call through a non-shadowing function value: also unbounded.
        return INF

    def _let_names(self, body) -> set:
        # All names bound by `let` in this scope (Eidos block-lets leak to the
        # enclosing scope, so a flat collection matches the real scoping). Used
        # to recognize indirect calls through shadowing local bindings.
        names: set = set()
        self._gather_lets(body, names)
        return names

    def _gather_lets(self, node, names: set) -> None:
        if isinstance(node, (list, tuple)):
            for x in node:
                self._gather_lets(x, names)
        elif isinstance(node, ast.FnDef):
            return  # a nested function has its own scope; don't cross into it
        elif isinstance(node, ast.Node):
            if isinstance(node, ast.Let):
                names.add(node.name)
            for f in dataclasses.fields(node):
                self._gather_lets(getattr(node, f.name), names)

    def _call_cost(self, name):
        if name in self._assumptions:
            # Recursive re-entry: return the current assumed cost.
            return self._assumptions[name]
        # Ascending cost fixpoint (dual of the checker's trust fixpoint). The
        # body cost is affine-with-max in the recursive assumption, so two
        # evaluations decide it exactly: a1 = cost assuming recursion is free,
        # a2 = cost assuming recursion costs a1. If they agree, a1 is the bound
        # (pure recursion -> 0; an effect only on the base case -> it fires
        # once). If a2 grew, an effect lies on the recursive path and fires
        # unboundedly -> infinity.
        fn = self.functions[name]
        body = fn.body
        self._assumptions[name] = 0
        # The body's scope: its parameters plus its own lets. These shadow
        # top-level function names, so calls to them are indirect (unbounded).
        saved_locals = self._locals
        self._locals = set(fn.params) | self._let_names(body)
        try:
            a1 = self._seq(body)
            self._assumptions[name] = a1
            a2 = self._seq(body)
        finally:
            del self._assumptions[name]
            self._locals = saved_locals
        return a1 if a2 == a1 else INF

    def _cost_If(self, node):
        return self._cost(node.cond) + max(
            self._seq(node.then_body), self._seq(node.else_body)
        )

    def _cost_Match(self, node):
        arms = [self._seq(body) for _name, _bindings, body in node.arms]
        return self._cost(node.scrutinee) + (max(arms) if arms else 0)

    def _cost_While(self, node):
        # A loop runs an unknown number of times, so any positive per-iteration
        # cost (condition or body) is unbounded -> infinity (mirrors the
        # recursion rule). MUST be explicit: the generic child-sum would count
        # the body once and undercount.
        if self._cost(node.cond) > 0 or self._seq(node.body) > 0:
            return INF
        return 0
