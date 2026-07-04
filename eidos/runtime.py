import operator
from dataclasses import dataclass

from . import ast
from .builtins import BUILTINS
from .checker import Context, Checker
from .parser import Program, parse
from .cost import CostAnalyzer
from .errors import EidosTypeError

_CMP_OPS = {
    "==": operator.eq, "!=": operator.ne, "<": operator.lt,
    ">": operator.gt, "<=": operator.le, ">=": operator.ge,
}


class EidosRuntimeError(Exception):
    """Raised for runtime safety violations or execution errors."""


class _ReturnSignal(Exception):
    """Internal control-flow signal carrying a function's return value."""

    def __init__(self, value):
        self.value = value


class _FunctionValue:
    """A first-class function value: a reference to a top-level function. At
    runtime it is concrete (a single name); the checker's set-valued version is
    only needed for the static over-approximation of branches."""

    __slots__ = ("name",)

    def __init__(self, name):
        self.name = name

    def __repr__(self):
        return f"<fn {self.name}>"

    def __eq__(self, other):
        return isinstance(other, _FunctionValue) and other.name == self.name

    def __hash__(self):
        return hash(("_FunctionValue", self.name))


class _EnumValue:
    """A payload-carrying variant value, e.g. Ok(42) -> _EnumValue('Ok', [42]).
    Nullary variants stay bare strings (backward compatible with extract/domain
    clamping); this wrapper is only used when a variant has a payload."""

    __slots__ = ("tag", "payloads")

    def __init__(self, tag, payloads):
        self.tag = tag
        self.payloads = payloads

    def __repr__(self):
        return f"{self.tag}({', '.join(repr(p) for p in self.payloads)})"

    def __eq__(self, other):
        return (isinstance(other, _EnumValue) and other.tag == self.tag
                and other.payloads == self.payloads)


@dataclass(frozen=True)
class SinkInvocation:
    name: str
    args: tuple


@dataclass
class ExecutionResult:
    trace: list
    env: dict


def _no_extractor(type_name, data):
    raise EidosRuntimeError(
        "this program uses extract<...> but no extractor was provided"
    )


class _Interpreter:
    def __init__(self, sources, extractor, capabilities, domains,
                 costs=None, budget=None, irreversible=None,
                 kinds=None, allowed_kinds=None, inputs=None):
        self.sources = sources
        self.extractor = extractor
        self.capabilities = capabilities
        self.domains = domains
        self.costs = costs or {}
        self.budget = budget
        self.irreversible = irreversible or set()
        self.kinds = kinds or {}
        self.allowed_kinds = allowed_kinds
        self.inputs = inputs or set()
        self.available = None  # None = full grant set (no `using` in effect)
        self.cost_spent = 0
        self.env = {}
        self.trace = []
        self.functions = {}
        self.variants = {}  # variant name -> enum name

    def run(self, nodes) -> "ExecutionResult":
        for node in nodes:
            if type(node).__name__ == "FnDef":
                self.functions[node.name] = node
            elif type(node).__name__ == "TypeDef":
                self._register_enum(node)
        for node in nodes:
            self._eval(node, Context.TOP)
        return ExecutionResult(self.trace, self.env)

    def _register_enum(self, node):
        names = [vname for vname, _params in node.variants]
        for vname in names:
            self.variants[vname] = node.name
        # The variant set is the enum's closed-type domain, so extract<Enum>
        # is clamped to it automatically (no caller-supplied domain needed).
        self.domains.setdefault(node.name, set(names))

    def _eval(self, node, ctx):
        method = getattr(self, f"_eval_{type(node).__name__}", None)
        if method is None:
            raise EidosRuntimeError(f"cannot execute {type(node).__name__}")
        return method(node, ctx)

    def _eval_Literal(self, node, ctx):
        return node.value

    def _eval_Var(self, node, ctx):
        if node.name in self.env:
            return self.env[node.name]
        if node.name in self.variants:
            return node.name  # an enum variant value is its own name
        if (node.name in self.functions or node.name in BUILTINS
                or node.name in self.capabilities):
            # A function, builtin, or capability used as a first-class value.
            return _FunctionValue(node.name)
        raise EidosRuntimeError(f"undefined variable: {node.name}")

    def _eval_TaintSource(self, node, ctx):
        if node.source not in self.sources:
            raise EidosRuntimeError(
                f"no data provided for source {node.source!r}"
            )
        return self.sources[node.source]

    def _eval_Combine(self, node, ctx):
        left = self._eval(node.left, ctx)
        right = self._eval(node.right, ctx)
        if isinstance(left, int) and isinstance(right, int):
            return left + right
        return str(left) + str(right)

    def _eval_Arith(self, node, ctx):
        left = self._eval(node.left, ctx)
        right = self._eval(node.right, ctx)
        return left - right if node.op == "-" else left * right

    def _eval_ListLit(self, node, ctx):
        return [self._eval(e, ctx) for e in node.elements]

    def _eval_Index(self, node, ctx):
        container = self._eval(node.container, ctx)
        index = self._eval(node.index, ctx)
        try:
            return container[index]
        except (IndexError, TypeError) as e:
            raise EidosRuntimeError(f"index error: {e}")

    def _eval_RecordLit(self, node, ctx):
        return {name: self._eval(value, ctx) for name, value in node.fields}

    def _eval_MapLit(self, node, ctx):
        return {self._eval(k, ctx): self._eval(v, ctx) for k, v in node.entries}

    def _eval_Field(self, node, ctx):
        record = self._eval(node.record, ctx)
        return record[node.name]

    def _eval_Let(self, node, ctx):
        value = self._eval(node.value, ctx)
        self.env[node.name] = value
        return value

    def _eval_Compare(self, node, ctx):
        left = self._eval(node.left, ctx)
        right = self._eval(node.right, ctx)
        return _CMP_OPS[node.op](left, right)

    def _eval_BoolOp(self, node, ctx):
        left = self._eval(node.left, ctx)
        if node.op == "and":
            return self._eval(node.right, ctx) if left else left
        return left if left else self._eval(node.right, ctx)

    def _eval_Not(self, node, ctx):
        return not self._eval(node.operand, ctx)

    def _eval_If(self, node, ctx):
        if self._eval(node.cond, ctx):
            for stmt in node.then_body:
                self._eval(stmt, ctx)
        else:
            for stmt in node.else_body:
                self._eval(stmt, ctx)
        return None

    def _eval_Extract(self, node, ctx):
        type_name = node.target_type.name
        data = self._eval(node.source, ctx)
        value = self.extractor(type_name, data)
        # Domain membership uses set equality, which assumes the domain and
        # extracted values share a type (the corpus uses strings). For mixed
        # numeric/bool domains a type-aware check would be needed (see spec
        # "open questions": typed domains).
        if type_name in self.domains and value not in self.domains[type_name]:
            raise EidosRuntimeError(
                f"extraction produced a value outside closed type "
                f"{type_name!r}: the untrusted extractor tried to escape its "
                f"declared domain"
            )
        return value

    def _eval_QuarantinedBlock(self, node, ctx):
        for stmt in node.body:
            self._eval(stmt, Context.QUARANTINED)
        return None

    def _eval_PrivilegedBlock(self, node, ctx):
        if ctx == Context.QUARANTINED:
            raise EidosRuntimeError(
                "a privileged block cannot run inside a quarantined block"
            )
        for stmt in node.body:
            self._eval(stmt, Context.PRIVILEGED)
        return None

    def _eval_CommitBlock(self, node, ctx):
        if ctx == Context.QUARANTINED:
            raise EidosRuntimeError(
                "a commit block cannot run inside a quarantined block"
            )
        for stmt in node.body:
            self._eval(stmt, Context.COMMIT)
        return None

    def _eval_UsingBlock(self, node, ctx):
        if ctx == Context.QUARANTINED:
            raise EidosRuntimeError(
                "a using block cannot run inside a quarantined block"
            )
        requested = set(node.caps)
        new_available = (requested if self.available is None
                         else self.available & requested)
        inner = Context.COMMIT if ctx == Context.COMMIT else Context.PRIVILEGED
        saved = self.available
        self.available = new_available
        try:
            for stmt in node.body:
                self._eval(stmt, inner)
        finally:
            self.available = saved
        return None

    def _eval_TypeDef(self, node, ctx):
        self._register_enum(node)
        return None

    def _eval_Match(self, node, ctx):
        value = self._eval(node.scrutinee, ctx)
        if isinstance(value, _EnumValue):
            tag, payloads = value.tag, value.payloads
        else:
            tag, payloads = value, []  # nullary variant: a bare string
        for pname, bindings, body in node.arms:
            if pname == "_" or pname == tag:
                for b, p in zip(bindings, payloads):
                    self.env[b] = p
                for stmt in body:
                    self._eval(stmt, ctx)
                return None
        return None

    def _eval_FnDef(self, node, ctx):
        self.functions[node.name] = node
        return None

    def _eval_Assign(self, node, ctx):
        value = self._eval(node.value, ctx)
        target = node.target
        if isinstance(target, ast.Var):
            self.env[target.name] = value
            return value
        # Copy-on-write: replace the container with a modified copy so the
        # mutation never leaks through an alias (value semantics).
        if isinstance(target, ast.Index):
            base = target.container.name
            index = self._eval(target.index, ctx)
            cont = self.env[base]
            new = dict(cont) if isinstance(cont, dict) else list(cont)
            new[index] = value
            self.env[base] = new
            return value
        if isinstance(target, ast.Field):
            base = target.record.name
            new = dict(self.env[base])
            new[target.name] = value
            self.env[base] = new
            return value
        raise EidosRuntimeError("invalid assignment target")

    def _eval_While(self, node, ctx):
        while self._eval(node.cond, ctx):
            for stmt in node.body:
                self._eval(stmt, ctx)
        return None

    def _eval_Return(self, node, ctx):
        raise _ReturnSignal(self._eval(node.value, ctx))

    def _call_fn(self, name, arg_values, ctx):
        if name in BUILTINS:
            return BUILTINS[name].impl(arg_values)
        if name not in self.functions:
            if name in self.inputs:
                return self._fire_input(name, arg_values)  # input token
            return self._fire_effect(name, arg_values, ctx)  # capability token
        fn = self.functions[name]
        saved_env = self.env
        self.env = dict(zip(fn.params, arg_values))
        result = None
        try:
            for stmt in fn.body:
                self._eval(stmt, ctx)
        except _ReturnSignal as signal:
            result = signal.value
        self.env = saved_env
        return result

    def _eval_SinkCall(self, node, ctx):
        if node.name in BUILTINS:
            arg_values = [self._eval(a, ctx) for a in node.args]
            return BUILTINS[node.name].impl(arg_values)
        if node.name in self.env:
            callee = self.env[node.name]
            if not isinstance(callee, _FunctionValue):
                raise EidosRuntimeError(f"{node.name!r} is not a function")
            arg_values = [self._eval(a, ctx) for a in node.args]
            return self._call_fn(callee.name, arg_values, ctx)
        if node.name in self.functions:
            arg_values = [self._eval(a, ctx) for a in node.args]
            return self._call_fn(node.name, arg_values, ctx)
        if node.name in self.variants:
            return _EnumValue(node.name,
                              [self._eval(a, ctx) for a in node.args])
        if node.name in self.inputs:
            arg_values = [self._eval(a, ctx) for a in node.args]
            return self._fire_input(node.name, arg_values)
        arg_values = [self._eval(a, ctx) for a in node.args]
        return self._fire_effect(node.name, arg_values, ctx)

    def _fire_input(self, name, arg_values):
        # An input capability returns (tainted) external data; no context gate
        # (the checker ensured it is outside a privileged block).
        if name not in self.capabilities:
            raise EidosRuntimeError(f"ungranted capability: {name!r}")
        result = self.capabilities[name](arg_values)
        self.trace.append(SinkInvocation(name, tuple(arg_values)))
        return result

    def _fire_effect(self, name, arg_values, ctx):
        # The full runtime effect gate — shared by a direct sink call and an
        # indirect invocation of a capability token (defense-in-depth mirroring
        # the checker's _apply_effect).
        if ctx not in (Context.PRIVILEGED, Context.COMMIT):
            raise EidosRuntimeError(
                f"capability {name!r} can only run inside a privileged block"
            )
        if name in self.irreversible and ctx != Context.COMMIT:
            raise EidosRuntimeError(
                f"irreversible effect {name!r} can only run inside a "
                f"commit block"
            )
        if self.allowed_kinds is not None:
            kind = self.kinds.get(name, "effect")
            if kind not in self.allowed_kinds:
                raise EidosRuntimeError(
                    f"effect {name!r} (kind {kind!r}) is not permitted by "
                    f"the program's allow policy"
                )
        if self.available is not None and name not in self.available:
            raise EidosRuntimeError(
                f"capability {name!r} is not available in this scope "
                f"(attenuated by `using`)"
            )
        if name not in self.capabilities:
            raise EidosRuntimeError(f"ungranted capability: {name!r}")
        cost = self.costs.get(name, 1)
        if self.budget is not None and self.cost_spent + cost > self.budget:
            raise EidosRuntimeError(
                f"cost budget exceeded at runtime: effect {name!r} "
                f"(cost {cost}) would exceed budget {self.budget}"
            )
        self.cost_spent += cost
        result = self.capabilities[name](arg_values)
        self.trace.append(SinkInvocation(name, tuple(arg_values)))
        return result


def run(program, *, sources=None, extractor=None, capabilities=None,
        domains=None, costs=None, budget=None, irreversible=None,
        kinds=None, allowed_kinds=None, inputs=None) -> ExecutionResult:
    if isinstance(program, Program):
        body = program.body
        if costs is None:
            costs = program.costs
        if budget is None:
            budget = program.budget
        if irreversible is None:
            irreversible = set(program.irreversible)
        if kinds is None:
            kinds = program.kinds
        if allowed_kinds is None:
            allowed_kinds = program.allowed_kinds
        if inputs is None:
            inputs = set(program.inputs)
    else:
        body = program
    interp = _Interpreter(
        sources or {}, extractor or _no_extractor, capabilities or {},
        domains or {}, costs, budget, irreversible, kinds, allowed_kinds,
        inputs,
    )
    return interp.run(body)


def run_source(src, *, sources=None, extractor=None, capabilities=None,
               domains=None, resolver=None) -> ExecutionResult:
    """Parse, type-check, then execute Eidos source. Raises EidosSyntaxError
    or EidosTypeError before any execution if the program is malformed or
    unsafe; otherwise runs it and returns the ExecutionResult. Imports are
    resolved through `resolver(name) -> source`."""
    from .modules import load_imports
    program = parse(src)
    body = load_imports(program, resolver) + program.body
    Checker(sinks=set(program.sinks),
            irreversible=set(program.irreversible),
            confidence_req=dict(program.confidence_req),
            kinds=dict(program.kinds),
            allowed_kinds=program.allowed_kinds,
            inputs=set(program.inputs),
            trusted_reads=set(program.trusted_reads)).check_program(body)
    if program.budget is not None:
        CostAnalyzer(program.costs, program.budget,
                     set(program.sinks)).check(body)
    return run(body, sources=sources, extractor=extractor,
               capabilities=capabilities, domains=domains,
               costs=program.costs, budget=program.budget,
               irreversible=set(program.irreversible),
               kinds=program.kinds, allowed_kinds=program.allowed_kinds,
               inputs=set(program.inputs))
