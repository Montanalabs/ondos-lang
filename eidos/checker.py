from dataclasses import dataclass
from enum import Enum, auto

from . import ast
from .builtins import BUILTINS
from .errors import EidosTypeError
from .trust import Trust, Trusted, Tainted, join
from .types import BaseType, BOOL, FUNC, INT, LIST, MAP, RECORD, STR, UNIT, one_of


# Type-lattice bottom: the as-yet-unknown return type of a recursive call during
# fixpoint iteration. It propagates through type-inspecting operations (rather
# than tripping a type error) until a concrete base-case return resolves the
# function's real type; if it never resolves (a function with no concrete
# return), it normalizes to UNIT. It only ever exists transiently inside the
# fixpoint, so it never escapes to a caller.
BOTTOM = BaseType("⊥", closed=True)

# A value's STRUCTURE (record field nesting) is not a bounded-height lattice — a
# loop/recursion can deepen a record without bound (`x = {a: x}`). To keep the
# fixpoints terminating, bound the structural recursion of _join_tv/_sig (deeper
# nesting collapses; a record's top-level trust already over-approximates its
# fields' trust, so the collapse stays sound) and cap fixpoint iterations.
# Kept small: it also bounds the length of a deepening-argument recursion chain
# (distinct fixpoint keys), whose re-descent is exponential in that length.
_MAX_SHAPE_DEPTH = 3
_MAX_FIXPOINT_ITERS = 10000
# Hard backstop on nested call descent (independent of shape): beyond this a call
# is widened to a conservative TAINTED result. Far above any real recursion,
# which re-enters on a repeated argument signature within a step or two.
_MAX_CALL_DEPTH = 200


class Context(Enum):
    TOP = auto()
    QUARANTINED = auto()
    PRIVILEGED = auto()
    COMMIT = auto()


# Contexts that hold capabilities and must never touch tainted data. COMMIT is
# a privileged-class scope that additionally permits irreversible effects.
_PRIVILEGED_CLASS = (Context.PRIVILEGED, Context.COMMIT)


@dataclass
class TypedValue:
    base_type: BaseType
    trust: Trust
    element_type: BaseType | None = None  # element type for LIST values
    fields: dict | None = None            # name -> TypedValue for RECORD values
    confidence: int = 100                 # declared certainty floor, 0-100
    fn_targets: frozenset | None = None   # target fn names for FUNC values
    variants: dict | None = None          # variant name -> [payload TypedValues]


class Checker:
    def __init__(self, sinks: set[str] | None = None,
                 irreversible: set[str] | None = None,
                 confidence_req: dict | None = None,
                 kinds: dict | None = None,
                 allowed_kinds: frozenset | None = None,
                 inputs: set | None = None,
                 trusted_reads: set | None = None):
        self.sinks = sinks or set()
        self.inputs = inputs or set()  # capabilities that RETURN data
        self.trusted_reads = trusted_reads or set()  # ...whose result is trusted
        self.irreversible = irreversible or set()
        self.confidence_req = confidence_req or {}
        self.kinds = kinds or {}
        self.allowed_kinds = allowed_kinds  # None = no policy (all permitted)
        self.available: set | None = None   # None = full grant set (no `using`)
        self.env: dict[str, TypedValue] = {}
        self.functions: dict[str, ast.FnDef] = {}
        self.enums: dict[str, list[str]] = {}      # enum name -> variant names
        self.variant_to_enum: dict[str, str] = {}  # variant name -> enum name
        self.variant_arity: dict[str, int] = {}    # variant name -> payload arity
        self._call_stack: list[str] = []
        self._return: TypedValue = TypedValue(UNIT, Trusted())
        # --- SCC-based demand fixpoint solver -----------------------------
        # A monovariant-per-(fn, arg-signature, context) interprocedural
        # analysis. A naive per-call fixpoint re-analyses each mutually-recursive
        # member on every iteration of every ancestor's fixpoint, which explodes
        # on a large call graph (e.g. a self-hosted parser). Instead we discover
        # strongly-connected components of the call graph on the fly (Tarjan) and
        # iterate each SCC to a joint fixpoint exactly once, then memoize every
        # member. The node key folds in the ambient authority (privilege context
        # + attenuation set) so a result proven under one authority is never
        # reused under another.
        self._scc_stable: dict = {}     # node -> finalized TypedValue
        self._scc_est: dict = {}        # node -> current fixpoint estimate
        self._scc_index: dict = {}      # node -> Tarjan DFS index
        self._scc_low: dict = {}        # node -> Tarjan lowlink
        self._scc_node: dict = {}       # node -> (name, fn, arg_values, ctx)
        self._scc_stack: list = []      # Tarjan DFS stack
        self._scc_onstack: set = set()  # nodes on the DFS stack
        self._scc_iterating: set = set()  # nodes in the SCC currently converging
        self._scc_selfrec: set = set()  # nodes observed to call themselves
        self._scc_counter: int = 0
        self._scc_cur = None            # node whose body is being evaluated
        # Intern each deep node key ((fn,argsig),ctx,available) to a small int so
        # the hot _scc_* dict/set operations hash ints, not deep recursive-ADT
        # signature tuples (which dominated profiling). Bijective — pure speedup.
        self._node_ids: dict = {}

    def check_program(self, nodes: list[ast.Node]) -> None:
        # Raise the first error (backward-compatible single-error API).
        errors = self.check_all(nodes)
        if errors:
            raise errors[0]

    def check_all(self, nodes: list[ast.Node]) -> list:
        # Collect ALL top-level errors for multi-error reporting. Diagnostics
        # only — a program with any error is still rejected — so continuing past
        # an error can never admit an unsafe program.
        errors = []
        # pre-pass: register function and type definitions (forward references)
        for node in nodes:
            if isinstance(node, ast.FnDef):
                self.functions[node.name] = node
            elif isinstance(node, ast.TypeDef):
                try:
                    self._register_enum(node)
                except EidosTypeError as e:
                    errors.append(e)
        for node in nodes:
            try:
                self.check(node, Context.TOP)
            except EidosTypeError as e:
                errors.append(e)
                # Recovery: bind a failed `let` name so later uses don't cascade
                # into spurious "undefined variable" errors.
                if isinstance(node, ast.Let):
                    self.env[node.name] = TypedValue(BOTTOM, Trusted())
        return errors

    def _register_enum(self, node: ast.TypeDef) -> None:
        if node.name in self.enums:
            raise EidosTypeError(f"type '{node.name}' is already defined")
        seen = set()
        for vname, params in node.variants:
            if vname in self.variant_to_enum:
                raise EidosTypeError(
                    f"variant '{vname}' is already defined by enum "
                    f"'{self.variant_to_enum[vname]}'"
                )
            if vname in seen:
                raise EidosTypeError(
                    f"duplicate variant '{vname}' in type '{node.name}'"
                )
            seen.add(vname)
        self.enums[node.name] = [vname for vname, _ in node.variants]
        for vname, params in node.variants:
            self.variant_to_enum[vname] = node.name
            self.variant_arity[vname] = len(params)

    def check(self, node: ast.Node, ctx: Context) -> TypedValue:
        method = getattr(self, f"_check_{type(node).__name__}", None)
        if method is None:
            raise EidosTypeError(f"no checker rule for {type(node).__name__}")
        try:
            return method(node, ctx)
        except EidosTypeError as e:
            # Attach the position of the most specific node under check (an inner
            # node's check annotates first; outer frames see it already set).
            if e.line is None and getattr(node, "line", None) is not None:
                e.line, e.col = node.line, node.col
            raise

    @staticmethod
    def _min_conf(*tvs: TypedValue) -> int:
        # Confidence flows by min (least-confident wins) — the dual of trust's
        # join (least-trusted wins). Closes laundering through computation.
        return min((tv.confidence for tv in tvs), default=100)

    # --- recursion fixpoint helpers ------------------------------------

    @staticmethod
    def _bottom() -> TypedValue:
        # Lattice bottom of the return value: unknown type, most trusted, most
        # confident. The type ascends to a concrete one as base cases resolve.
        return TypedValue(BOTTOM, Trusted(), confidence=100)

    @classmethod
    def _sig(cls, tv: TypedValue, _depth: int = 0):
        # A hashable, structural signature capturing every taint-relevant part
        # of an argument (trust + confidence + shape, including per-field). The
        # recursion assumption is keyed by this so taint passed *as an argument*
        # and returned at the base case is never laundered (a different arg
        # signature is a different key with its own fixpoint). Bounded depth so
        # an ever-deepening record argument cannot generate unbounded keys.
        fields = None
        if tv.fields is not None and _depth < _MAX_SHAPE_DEPTH:
            fields = tuple(sorted((n, cls._sig(f, _depth + 1))
                                  for n, f in tv.fields.items()))
        variants = None
        if tv.variants is not None and _depth < _MAX_SHAPE_DEPTH:
            variants = tuple(sorted(
                (k, tuple(cls._sig(p, _depth + 1) for p in ps))
                for k, ps in tv.variants.items()))
        return (tv.base_type, tv.trust, tv.confidence, tv.element_type, fields,
                tv.fn_targets, variants)

    @staticmethod
    def _reject_func_element(tv: TypedValue, where: str) -> None:
        # Function values may not be stored in containers yet: a function pulled
        # out by a tainted index would be attacker-controlled dispatch (the same
        # implicit-flow hazard `if`/`match` forbid on tainted data). Deferred.
        if tv.base_type == FUNC:
            raise EidosTypeError(
                f"function values cannot be stored in {where} (not yet supported)"
            )

    def _propagate_bottom(self, *tvs: TypedValue) -> TypedValue:
        # An operation on a still-unknown (BOTTOM) recursive result yields BOTTOM
        # this iteration, carrying the joined trust / min confidence. The real
        # type check runs once the type resolves at the fixpoint.
        trust = Trusted()
        for tv in tvs:
            trust = join(trust, tv.trust)
        return TypedValue(BOTTOM, trust, confidence=self._min_conf(*tvs))

    def _join_envs(self, a: dict, b: dict) -> dict:
        # Per-variable join of two trust environments (for the loop fixpoint):
        # a variable in both joins via _join_tv; one only on a side is carried.
        out = {}
        for name in set(a) | set(b):
            if name in a and name in b:
                out[name] = self._join_tv(a[name], b[name])
            else:
                out[name] = a[name] if name in a else b[name]
        return out

    def _join_tv(self, a: TypedValue, b: TypedValue, _depth: int = 0) -> TypedValue:
        if a is b:
            return a                    # join is idempotent (cheap fast-path)
        # Join of two return values over the product lattice: trust joins
        # (least-trusted wins), confidence is the min (least-confident wins).
        # Shape comes from the concrete (non-UNIT) operand; identical at the
        # fixpoint. Records join per field so nested taint also ascends. Beyond
        # _MAX_SHAPE_DEPTH the per-field structure is collapsed (fields dropped):
        # the record keeps its joined top-level trust, which already
        # over-approximates its fields' trust, so the collapse is sound and the
        # fixpoint cannot diverge on an unboundedly-deepening record.
        base = b.base_type if a.base_type == BOTTOM else a.base_type
        elem = a.element_type if a.element_type not in (None, UNIT, BOTTOM) \
            else b.element_type
        fields = None
        if (a.fields is not None or b.fields is not None) \
                and _depth < _MAX_SHAPE_DEPTH:
            fa, fb = a.fields or {}, b.fields or {}
            fields = {}
            for n in set(fa) | set(fb):
                if n in fa and n in fb:
                    fields[n] = self._join_tv(fa[n], fb[n], _depth + 1)
                else:
                    fields[n] = fa.get(n, fb.get(n))
        targets = None
        if a.fn_targets is not None or b.fn_targets is not None:
            targets = (a.fn_targets or frozenset()) | (b.fn_targets or frozenset())
        merged_variants = None
        if (a.variants is not None or b.variants is not None) \
                and _depth < _MAX_SHAPE_DEPTH:
            va, vb = a.variants or {}, b.variants or {}
            merged_variants = {}
            for k in set(va) | set(vb):
                if k in va and k in vb:
                    pa, pb = va[k], vb[k]
                    merged_variants[k] = [self._join_tv(pa[i], pb[i], _depth + 1)
                                          for i in range(min(len(pa), len(pb)))]
                else:
                    merged_variants[k] = va.get(k, vb.get(k))
        return TypedValue(base, join(a.trust, b.trust), element_type=elem,
                          fields=fields, confidence=min(a.confidence, b.confidence),
                          fn_targets=targets, variants=merged_variants)

    # --- expressions ---------------------------------------------------

    def _check_Literal(self, node: ast.Literal, ctx: Context) -> TypedValue:
        return TypedValue(node.base_type, Trusted())

    def _check_TaintSource(self, node: ast.TaintSource, ctx: Context) -> TypedValue:
        if ctx in _PRIVILEGED_CLASS:
            raise EidosTypeError(
                f"privileged context cannot introduce tainted data "
                f"(tainted<{node.source}>)"
            )
        return TypedValue(node.base_type, Tainted(node.source))

    def _check_Var(self, node: ast.Var, ctx: Context) -> TypedValue:
        if node.name not in self.env:
            # A bare name may be an enum variant constructor (a trusted literal
            # of its enum's closed type), e.g. `Red` for `type Color = Red|...`.
            if node.name in self.variant_to_enum:
                enum_name = self.variant_to_enum[node.name]
                if self.variant_arity[node.name] != 0:
                    raise EidosTypeError(
                        f"variant '{node.name}' expects "
                        f"{self.variant_arity[node.name]} argument(s); construct "
                        f"it as {node.name}(...)"
                    )
                return TypedValue(one_of(enum_name), Trusted(),
                                  variants={node.name: []})
            # A bare name may be a top-level function used as a value: a trusted
            # function reference. Authority is decided at the call site, not here.
            if (node.name in self.functions or node.name in BUILTINS
                    or node.name in self.sinks):
                # A function, builtin, or capability (sink) used as a value: a
                # trusted first-class token. Capability authority stays ambient.
                return TypedValue(FUNC, Trusted(),
                                  fn_targets=frozenset({node.name}))
            raise EidosTypeError(f"undefined variable: {node.name}")
        tv = self.env[node.name]
        # Scalars are rejected early here; containers (list/record) defer to
        # element/field access + the sink check, so per-field/element trust is
        # preserved without losing soundness (a tainted value still cannot
        # reach a sink).
        if (ctx in _PRIVILEGED_CLASS and isinstance(tv.trust, Tainted)
                and tv.base_type not in (LIST, RECORD, MAP)):
            raise EidosTypeError(
                f"privileged context cannot touch tainted value "
                f"'{node.name}' (tainted<{tv.trust.source}>)"
            )
        return tv

    def _check_Let(self, node: ast.Let, ctx: Context) -> TypedValue:
        tv = self.check(node.value, ctx)
        self.env[node.name] = tv
        return tv

    def _check_Assign(self, node: ast.Assign, ctx: Context) -> TypedValue:
        value = self.check(node.value, ctx)
        target = node.target
        if isinstance(target, ast.Var):
            if target.name not in self.env:
                raise EidosTypeError(
                    f"cannot assign to undefined variable '{target.name}'; use "
                    f"'let' to introduce it"
                )
            self.env[target.name] = value
            return value
        if isinstance(target, ast.Index):
            return self._assign_index(target, value, ctx)
        if isinstance(target, ast.Field):
            return self._assign_field(target, value, ctx)
        raise EidosTypeError(
            "invalid assignment target (assign to a variable, element, or field)"
        )

    def _assign_base(self, base_node):
        if not isinstance(base_node, ast.Var):
            raise EidosTypeError(
                "can only assign to an element/field of a named variable"
            )
        if base_node.name not in self.env:
            raise EidosTypeError(
                f"cannot assign to undefined variable '{base_node.name}'"
            )
        return base_node.name

    def _assign_index(self, target, value, ctx) -> TypedValue:
        base = self._assign_base(target.container)
        cont = self.env[base]
        idx = self.check(target.index, ctx)
        if cont.base_type not in (LIST, MAP):
            raise EidosTypeError("only elements of a list or map can be assigned")
        if cont.base_type == LIST and idx.base_type != INT:
            raise EidosTypeError("list index must be an int")
        # Container-level taint: the assigned value (and a map key) join in. A
        # NEW TypedValue is bound (never in-place), so aliases and fixpoint
        # snapshots that share the old container are unaffected.
        trust = join(cont.trust, value.trust)
        if cont.base_type == MAP:
            trust = join(trust, idx.trust)
        elem = cont.element_type if cont.element_type not in (None, UNIT) \
            else value.base_type
        self.env[base] = TypedValue(
            cont.base_type, trust, element_type=elem,
            confidence=min(cont.confidence, value.confidence))
        return value

    def _assign_field(self, target, value, ctx) -> TypedValue:
        base = self._assign_base(target.record)
        rec = self.env[base]
        if rec.base_type != RECORD or rec.fields is None:
            raise EidosTypeError("only fields of a record can be assigned")
        # Per-field taint, value semantics: copy the fields dict, set this
        # field, recompute the record's container trust as the field join.
        fields = dict(rec.fields)
        fields[target.name] = value
        trust = Trusted()
        conf = 100
        for tv in fields.values():
            trust = join(trust, tv.trust)
            conf = min(conf, tv.confidence)
        self.env[base] = TypedValue(RECORD, trust, fields=fields, confidence=conf)
        return value

    # --- the trust-boundary crossing -----------------------------------

    def _check_Extract(self, node: ast.Extract, ctx: Context) -> TypedValue:
        if ctx != Context.QUARANTINED:
            raise EidosTypeError(
                "extract<T> is only allowed inside a quarantined block"
            )
        if not node.target_type.closed:
            raise EidosTypeError(
                f"extract<{node.target_type.name}> requires a closed type; "
                f"'{node.target_type.name}' is open (free-form), which would "
                f"let injected instructions cross the trust boundary"
            )
        tname = node.target_type.name
        if tname in self.enums and any(
                self.variant_arity[v] for v in self.enums[tname]):
            raise EidosTypeError(
                f"extract<{tname}> is not supported: '{tname}' has payload-"
                f"carrying variants; extract supports nullary enums only"
            )
        # The source may be tainted — that is the whole point of extraction.
        self.check(node.source, ctx)
        return TypedValue(node.target_type, Trusted(),
                          confidence=node.confidence)

    # --- sinks and blocks ----------------------------------------------

    # --- functions -----------------------------------------------------

    def _check_FnDef(self, node: ast.FnDef, ctx: Context) -> TypedValue:
        # Bodies are checked per call site (context-sensitive), not here.
        return TypedValue(UNIT, Trusted())

    def _check_Return(self, node: ast.Return, ctx: Context) -> TypedValue:
        if not self._call_stack:
            raise EidosTypeError("'return' outside of a function")
        value = self.check(node.value, ctx)
        # Join every return reached in the body: a function's result is the
        # least-trusted/least-confident over all its return sites. Taking the
        # last return alone would lose a tainted branch under the fixpoint.
        self._return = self._join_tv(self._return, value)
        return value

    def _check_call(self, node: ast.SinkCall, ctx: Context) -> TypedValue:
        # Direct call: the callee is a top-level function name.
        arg_values = [self.check(arg, ctx) for arg in node.args]
        return self._dispatch_call([node.name], arg_values, ctx)

    def _check_indirect_call(self, node: ast.SinkCall, ctx: Context) -> TypedValue:
        # Indirect call: the callee is a variable holding a function value.
        callee = self.env[node.name]
        if callee.base_type != FUNC or callee.fn_targets is None:
            raise EidosTypeError(
                f"'{node.name}' is not a function and cannot be called"
            )
        if isinstance(callee.trust, Tainted):
            # Defense-in-depth: untrusted dispatch is attacker-controlled
            # control flow (impossible to construct today, but never admit it).
            raise EidosTypeError(
                f"cannot call a tainted function value '{node.name}'"
            )
        arg_values = [self.check(arg, ctx) for arg in node.args]
        return self._dispatch_call(sorted(callee.fn_targets), arg_values, ctx)

    def _dispatch_call(self, target_names, arg_values, ctx) -> TypedValue:
        # Check every possible target body context-sensitively and join the
        # results (a function value may be a union of targets). Authority is the
        # call site's ambient context, so attenuation/privilege propagate in.
        result = None
        for name in target_names:
            if name in BUILTINS:
                tv = self._apply_builtin(name, arg_values)
            elif name in self.inputs:
                tv = self._apply_input(name, arg_values, ctx)
            elif name in self.sinks:
                tv = self._apply_effect(name, arg_values, ctx)
            else:
                fn = self.functions[name]
                if len(arg_values) != len(fn.params):
                    raise EidosTypeError(
                        f"function '{name}' expects {len(fn.params)} "
                        f"argument(s), got {len(arg_values)}"
                    )
                tv = self._call_one(name, fn, arg_values, ctx)
            result = tv if result is None else self._join_tv(result, tv)
        return result

    def _call_one(self, name, fn, arg_values, ctx) -> TypedValue:
        if any(a.base_type == BOTTOM for a in arg_values):
            # An argument's type is still resolving in the fixpoint (or this is a
            # statically-dead match arm binding a BOTTOM payload): defer the
            # call's resolution by propagating BOTTOM, rather than running the
            # body now and normalizing an unresolved result to UNIT — which would
            # spuriously fail a strict op like `*` on the returned UNIT in that
            # dead arm. Mirrors the builtin BOTTOM-argument rule.
            return self._propagate_bottom(*arg_values)
        key = (name, tuple(self._sig(a) for a in arg_values), ctx,
               None if self.available is None else frozenset(self.available))
        nid = self._node_ids.get(key)   # a monovariant node: (fn+argsig, authority)
        if nid is None:
            nid = len(self._node_ids)
            self._node_ids[key] = nid
        if nid in self._scc_stable:
            return self._scc_stable[nid]
        if nid in self._scc_onstack:
            # Back-edge in the Tarjan DFS: a cycle. Lower the current node's
            # lowlink and hand back the running estimate. If it targets the
            # current node itself, mark it self-recursive (so a singleton SCC
            # still gets iterated to a fixpoint).
            if self._scc_cur is not None:
                self._scc_low[self._scc_cur] = min(
                    self._scc_low[self._scc_cur], self._scc_index[nid])
                if nid == self._scc_cur:
                    self._scc_selfrec.add(nid)
            return self._scc_est[nid]
        if nid in self._scc_iterating:
            # A sibling in the SCC currently converging: use its latest estimate
            # (it gets its own turn in the round-robin) — do not re-descend.
            return self._scc_est[nid]
        if len(self._call_stack) >= _MAX_CALL_DEPTH:
            # Backstop against an unbounded descent chain (an ever-deepening
            # argument that never repeats a signature): widen to the conservative
            # top — tainted, zero confidence — which is always sound.
            return TypedValue(UNIT, Tainted("deep-recursion"), confidence=0)
        result = self._scc_solve(nid, name, fn, arg_values, ctx)
        # Tarjan tree-edge: propagate the child's lowlink up to the caller (only
        # lowers it when the child is still open — i.e. part of the caller's SCC).
        if self._scc_cur is not None:
            self._scc_low[self._scc_cur] = min(
                self._scc_low[self._scc_cur], self._scc_low[nid])
        return result

    def _scc_solve(self, nid, name, fn, arg_values, ctx) -> TypedValue:
        idx = self._scc_counter
        self._scc_counter += 1
        self._scc_index[nid] = idx
        self._scc_low[nid] = idx
        self._scc_stack.append(nid)
        self._scc_onstack.add(nid)
        self._scc_est[nid] = self._bottom()
        self._scc_node[nid] = (name, fn, arg_values, ctx)
        self._scc_est[nid] = self._eval_body(nid)
        if self._scc_low[nid] != idx:
            return self._scc_est[nid]       # not a root — the root will converge it
        # `nid` roots a strongly-connected component: pop it off the stack.
        comp = []
        while True:
            w = self._scc_stack.pop()
            self._scc_onstack.discard(w)
            comp.append(w)
            if w == nid:
                break
        # Iterate the SCC to a joint least fixpoint. A singleton with no self-call
        # is already final (one evaluation). Ascent is monotone over the finite
        # trust/confidence lattice (types resolve BOTTOM -> concrete, shape is
        # depth-bounded), so it converges; _MAX_FIXPOINT_ITERS is a backstop.
        if len(comp) > 1 or nid in self._scc_selfrec:
            for w in comp:
                self._scc_iterating.add(w)
            try:
                for _ in range(_MAX_FIXPOINT_ITERS):
                    changed = False
                    for w in comp:
                        nw = self._eval_body(w)
                        # Compare the depth-clamped SIGNATURE, not the raw
                        # TypedValue: a recursive ADT estimate nests one level
                        # deeper each round, so a structural `==` would overflow.
                        # _sig captures trust/confidence/type/shape up to the
                        # clamp — the same abstraction soundness is keyed on — so
                        # signature-stability is the correct convergence test.
                        if self._sig(nw) != self._sig(self._scc_est[w]):
                            self._scc_est[w] = nw
                            changed = True
                    if not changed:
                        break
                else:
                    raise EidosTypeError(
                        f"recursion in '{name}' did not stabilize — a return "
                        f"value grows without bound in structure; refactor so it "
                        f"has a fixed shape"
                    )
            finally:
                for w in comp:
                    self._scc_iterating.discard(w)
        for w in comp:
            self._scc_stable[w] = self._normalize(self._scc_est[w])
        return self._scc_stable[nid]

    def _eval_body(self, nid) -> TypedValue:
        # Evaluate one function body under the current estimates, returning the
        # join of its return sites. Safety errors raised here are monotone in the
        # safe direction (optimistic estimates are trusted / high-confidence /
        # BOTTOM, which never trip a spurious violation), so letting bodies raise
        # during iteration is sound — a real violation surfaces once estimates
        # ascend to their converged values.
        name, fn, arg_values, ctx = self._scc_node[nid]
        saved_env, saved_return, saved_cur = self.env, self._return, self._scc_cur
        self.env = dict(zip(fn.params, arg_values))
        self._return = self._bottom()
        self._scc_cur = nid
        self._call_stack.append(name)
        try:
            for stmt in fn.body:
                self.check(stmt, ctx)
            return self._return
        finally:
            self._call_stack.pop()
            self.env, self._return, self._scc_cur = saved_env, saved_return, saved_cur

    def _normalize(self, result) -> TypedValue:
        # A return type that never resolved (void function, or recursion with no
        # concrete base case) is UNIT to the caller — BOTTOM never escapes.
        if result.base_type == BOTTOM:
            return TypedValue(UNIT, result.trust, confidence=result.confidence)
        return result

    def _check_builtin(self, node: ast.SinkCall, ctx: Context) -> TypedValue:
        # Builtins are pure: no context/capability checks. The consequence
        # envelope is uniform — trust joins, confidence is the min — so each
        # builtin's own `check` only validates ordinary types.
        arg_tvs = [self.check(a, ctx) for a in node.args]
        return self._apply_builtin(node.name, arg_tvs)

    def _apply_builtin(self, name, arg_tvs) -> TypedValue:
        builtin = BUILTINS[name]
        if len(arg_tvs) != builtin.arity:
            raise EidosTypeError(
                f"{name}() expects {builtin.arity} argument(s), "
                f"got {len(arg_tvs)}"
            )
        if any(tv.base_type == BOTTOM for tv in arg_tvs):
            # An argument's type is still resolving in the fixpoint; defer the
            # builtin's type check to a later iteration.
            return self._propagate_bottom(*arg_tvs)
        base, element = builtin.check(arg_tvs)
        trust = Trusted()
        for tv in arg_tvs:
            trust = join(trust, tv.trust)
        return TypedValue(base, trust, element_type=element,
                          confidence=self._min_conf(*arg_tvs))

    def _check_SinkCall(self, node: ast.SinkCall, ctx: Context) -> TypedValue:
        if node.name in BUILTINS:
            return self._check_builtin(node, ctx)
        if node.name in self.env:
            # A local binding shadows a global name: it must be a function value.
            return self._check_indirect_call(node, ctx)
        if node.name in self.functions:
            return self._check_call(node, ctx)
        if node.name in self.variant_to_enum:
            return self._check_variant_construct(node, ctx)
        if node.name in self.inputs:
            arg_tvs = [self.check(a, ctx) for a in node.args]
            return self._apply_input(node.name, arg_tvs, ctx)
        if node.name not in self.sinks:
            raise EidosTypeError(f"unknown sink '{node.name}'")
        arg_tvs = [self.check(a, ctx) for a in node.args]
        return self._apply_effect(node.name, arg_tvs, ctx)

    def _apply_input(self, name, arg_tvs, ctx) -> TypedValue:
        # A data-returning capability (a file/API read). An `input` cap returns
        # TAINTED data and, like fetch, cannot run in a privileged block; a
        # `trusted` cap is an ESCAPE HATCH returning TRUSTED data (the developer
        # vouches for the source — e.g. reading its own source for self-hosting)
        # and so is allowed anywhere. Both are gated by the allow policy + using.
        is_trusted = name in self.trusted_reads
        if ctx in _PRIVILEGED_CLASS and not is_trusted:
            raise EidosTypeError(
                f"input capability '{name}' introduces tainted data and cannot "
                f"be used in a privileged block"
            )
        if self.allowed_kinds is not None:
            kind = self.kinds.get(name, "effect")
            if kind not in self.allowed_kinds:
                raise EidosTypeError(
                    f"input '{name}' has kind '{kind}', not permitted by the "
                    f"program's allow policy "
                    f"{{{', '.join(sorted(self.allowed_kinds))}}}"
                )
        if self.available is not None and name not in self.available:
            raise EidosTypeError(
                f"capability '{name}' is not available in this scope "
                f"(attenuated by `using`)"
            )
        return TypedValue(STR, Trusted() if is_trusted else Tainted(name))

    def _check_variant_construct(self, node, ctx) -> TypedValue:
        vname = node.name
        arity = self.variant_arity[vname]
        if len(node.args) != arity:
            raise EidosTypeError(
                f"variant '{vname}' expects {arity} argument(s), "
                f"got {len(node.args)}"
            )
        payloads = [self.check(a, ctx) for a in node.args]
        trust = Trusted()
        for tv in payloads:
            trust = join(trust, tv.trust)
        # A variant value's container trust is the join of its payloads (so it
        # can't reach a sink whole if a payload is tainted); the tag is trusted.
        return TypedValue(one_of(self.variant_to_enum[vname]), trust,
                          variants={vname: payloads},
                          confidence=self._min_conf(*payloads))

    def _apply_effect(self, name, arg_tvs, ctx) -> TypedValue:
        # The full effect gate — shared by a direct sink call and an indirect
        # invocation of a capability token. Authority is ambient (the token
        # names a capability; it does not confer authority).
        if ctx == Context.QUARANTINED:
            raise EidosTypeError(
                f"capability '{name}' cannot be used in a quarantined block "
                f"(quarantined code holds no capabilities)"
            )
        if ctx not in _PRIVILEGED_CLASS:
            raise EidosTypeError(
                f"capability '{name}' must be used inside a privileged block"
            )
        if name in self.irreversible and ctx != Context.COMMIT:
            raise EidosTypeError(
                f"irreversible effect '{name}' must be performed in a "
                f"commit block (the explicit point of no return)"
            )
        if self.allowed_kinds is not None:
            kind = self.kinds.get(name, "effect")
            if kind not in self.allowed_kinds:
                raise EidosTypeError(
                    f"effect '{name}' has kind '{kind}', not permitted by "
                    f"the program's allow policy "
                    f"{{{', '.join(sorted(self.allowed_kinds))}}}"
                )
        if self.available is not None and name not in self.available:
            raise EidosTypeError(
                f"capability '{name}' is not available in this scope "
                f"(attenuated by `using`)"
            )
        required = self.confidence_req.get(name, 0)
        for i, tv in enumerate(arg_tvs):
            if isinstance(tv.trust, Tainted):
                raise EidosTypeError(
                    f"capability '{name}' argument {i} is "
                    f"tainted<{tv.trust.source}>; effects require trusted values"
                )
            if tv.confidence < required:
                raise EidosTypeError(
                    f"capability '{name}' argument {i} has confidence "
                    f"{tv.confidence}, below the required {required}; extract "
                    f"it at a higher confidence before using it here"
                )
        return TypedValue(UNIT, Trusted())

    def _check_QuarantinedBlock(
        self, node: ast.QuarantinedBlock, ctx: Context
    ) -> TypedValue:
        return self._check_block(node.body, Context.QUARANTINED)

    def _check_PrivilegedBlock(
        self, node: ast.PrivilegedBlock, ctx: Context
    ) -> TypedValue:
        if ctx == Context.QUARANTINED:
            raise EidosTypeError(
                "a privileged block cannot be opened inside a quarantined "
                "block (quarantined code holds no capabilities)"
            )
        return self._check_block(node.body, Context.PRIVILEGED)

    def _check_CommitBlock(
        self, node: ast.CommitBlock, ctx: Context
    ) -> TypedValue:
        if ctx == Context.QUARANTINED:
            raise EidosTypeError(
                "a commit block cannot be opened inside a quarantined block "
                "(quarantined code holds no capabilities)"
            )
        return self._check_block(node.body, Context.COMMIT)

    def _check_UsingBlock(
        self, node: ast.UsingBlock, ctx: Context
    ) -> TypedValue:
        if ctx == Context.QUARANTINED:
            raise EidosTypeError(
                "a using block cannot be opened inside a quarantined block "
                "(quarantined code holds no capabilities)"
            )
        for cap in node.caps:
            if cap not in self.sinks:
                raise EidosTypeError(
                    f"using references ungranted capability '{cap}'"
                )
        # Attenuate: narrow the available set (None = full grant set) to the
        # named capabilities. `using` can only ever drop authority.
        requested = set(node.caps)
        new_available = (requested if self.available is None
                         else self.available & requested)
        # Preserve the enclosing reversibility context; standalone `using`
        # establishes a (non-commit) privileged context.
        inner = Context.COMMIT if ctx == Context.COMMIT else Context.PRIVILEGED
        saved = self.available
        self.available = new_available
        try:
            return self._check_block(node.body, inner)
        finally:
            self.available = saved

    def _check_block(
        self, body: list[ast.Node], ctx: Context
    ) -> TypedValue:
        result = TypedValue(UNIT, Trusted())
        for stmt in body:
            result = self.check(stmt, ctx)
        return result

    def _check_Combine(self, node: ast.Combine, ctx: Context) -> TypedValue:
        left = self.check(node.left, ctx)
        right = self.check(node.right, ctx)
        if BOTTOM in (left.base_type, right.base_type):
            return self._propagate_bottom(left, right)
        left_int = left.base_type == INT
        right_int = right.base_type == INT
        if left_int and right_int:
            result_type = INT          # numeric add
        elif not left_int and not right_int:
            result_type = STR          # string concat (incl. closed-type values)
        else:
            raise EidosTypeError(
                "'+' cannot mix an int with a non-int operand"
            )
        return TypedValue(result_type, join(left.trust, right.trust),
                          confidence=self._min_conf(left, right))

    def _check_Arith(self, node: ast.Arith, ctx: Context) -> TypedValue:
        left = self.check(node.left, ctx)
        right = self.check(node.right, ctx)
        if BOTTOM in (left.base_type, right.base_type):
            return self._propagate_bottom(left, right)
        if left.base_type != INT or right.base_type != INT:
            raise EidosTypeError(f"'{node.op}' requires int operands")
        return TypedValue(INT, join(left.trust, right.trust),
                          confidence=self._min_conf(left, right))

    # --- lists ---------------------------------------------------------

    def _check_ListLit(self, node: ast.ListLit, ctx: Context) -> TypedValue:
        if not node.elements:
            return TypedValue(LIST, Trusted(), element_type=UNIT)
        elems = [self.check(e, ctx) for e in node.elements]
        for tv in elems:
            self._reject_func_element(tv, "a list")
        trust = elems[0].trust
        for tv in elems[1:]:
            trust = join(trust, tv.trust)
        return TypedValue(LIST, trust, element_type=elems[0].base_type,
                          confidence=self._min_conf(*elems))

    def _check_Index(self, node: ast.Index, ctx: Context) -> TypedValue:
        container = self.check(node.container, ctx)
        if container.base_type == BOTTOM:
            self.check(node.index, ctx)
            return self._propagate_bottom(container)
        if container.base_type == MAP:
            # Keys are dynamic, so we only check the key is well-typed; any
            # type may serve as a key. Conservative: the looked-up value
            # carries the whole map's trust (no per-key precision possible).
            self.check(node.index, ctx)
            return TypedValue(container.element_type or STR, container.trust,
                              confidence=container.confidence)
        if container.base_type != LIST:
            raise EidosTypeError("only lists and maps can be indexed")
        index = self.check(node.index, ctx)
        if index.base_type != INT:
            raise EidosTypeError("list index must be an int")
        # Conservative: an element carries the whole container's trust.
        return TypedValue(container.element_type or STR, container.trust,
                          confidence=container.confidence)

    # --- maps (conservative container-level taint) ---------------------

    def _check_MapLit(self, node: ast.MapLit, ctx: Context) -> TypedValue:
        if not node.entries:
            return TypedValue(MAP, Trusted(), element_type=UNIT)
        trust = Trusted()
        value_type = None
        conf = 100
        for key, value in node.entries:
            kt = self.check(key, ctx)
            vt = self.check(value, ctx)
            self._reject_func_element(kt, "a map")
            self._reject_func_element(vt, "a map")
            # A tainted key is as dangerous as a tainted value: dynamic keying
            # means we cannot say which entry is safe, so both join in.
            trust = join(join(trust, kt.trust), vt.trust)
            conf = min(conf, kt.confidence, vt.confidence)
            if value_type is None:
                value_type = vt.base_type
        return TypedValue(MAP, trust, element_type=value_type, confidence=conf)

    # --- records (per-field taint) -------------------------------------

    def _check_RecordLit(self, node: ast.RecordLit, ctx: Context) -> TypedValue:
        fields = {}
        trust = Trusted()
        for name, value in node.fields:
            tv = self.check(value, ctx)
            self._reject_func_element(tv, "a record")
            fields[name] = tv
            trust = join(trust, tv.trust)
        return TypedValue(RECORD, trust, fields=fields,
                          confidence=self._min_conf(*fields.values()))

    def _check_Field(self, node: ast.Field, ctx: Context) -> TypedValue:
        rec = self.check(node.record, ctx)
        if rec.base_type == BOTTOM:
            return self._propagate_bottom(rec)
        if rec.base_type == RECORD and rec.fields is None:
            # A record whose per-field detail was collapsed by fixpoint shape-
            # widening (pathologically deep nesting): conservatively give the
            # field the whole record's trust/confidence.
            return TypedValue(STR, rec.trust, confidence=rec.confidence)
        if rec.base_type != RECORD or rec.fields is None:
            raise EidosTypeError("only records have fields")
        if node.name not in rec.fields:
            raise EidosTypeError(f"record has no field '{node.name}'")
        # Per-field: the field carries its own trust, not the whole record's.
        return rec.fields[node.name]

    # --- sum types and pattern matching --------------------------------

    def _check_TypeDef(self, node: ast.TypeDef, ctx: Context) -> TypedValue:
        # Registration happened in the pre-pass; nothing to type-check here.
        return TypedValue(UNIT, Trusted())

    def _check_Match(self, node: ast.Match, ctx: Context) -> TypedValue:
        scrut = self.check(node.scrutinee, ctx)
        if scrut.base_type == BOTTOM:
            # Scrutinee type is still resolving in the fixpoint; check the arm
            # bodies but defer enum/exhaustiveness validation to a later pass.
            # Even here we MUST bind each arm's payload variables — a recursive
            # match on a not-yet-resolved (BOTTOM) scrutinee would otherwise see
            # its payload names as undefined (this is exactly what happens when a
            # recursive ADT traversal checks its non-matching arm). Bind them to
            # a type-flexible BOTTOM carrying the scrutinee's trust (sound: it is
            # >= any real payload's, and BOTTOM propagates instead of erroring).
            # A BOTTOM scrutinee never yields a runtime value, so the match is
            # effectively dead — we discard arm env effects (restore env_before).
            env_before = dict(self.env)
            for pname, bindings, body in node.arms:
                self.env = dict(env_before)
                if pname != "_":
                    for b in bindings:
                        self.env[b] = TypedValue(BOTTOM, scrut.trust,
                                                 confidence=scrut.confidence)
                self._check_block(body, ctx)
            self.env = env_before
            return TypedValue(UNIT, Trusted())
        enum_name = scrut.base_type.name
        if enum_name not in self.enums:
            raise EidosTypeError(
                f"match requires an enum value, got '{enum_name}'"
            )
        # The TAG of any enum value is trusted (chosen syntactically, or clamped
        # + trusted by extract — you cannot branch on tainted data to pick a
        # variant), so matching is always safe. A tainted PAYLOAD flows to the
        # bound variable (blocked from a sink), not to the branch choice.
        variants = self.enums[enum_name]
        covered: set[str] = set()
        has_wildcard = False
        # Each arm is checked from the same pre-match env and the results joined
        # (one arm runs — the outcome is the join), so a mutation/let in one arm
        # is not laundered by another arm. Same rule as If.
        env_before = dict(self.env)
        arm_env = None
        for pname, bindings, body in node.arms:
            if pname == "_":
                has_wildcard = True
                if bindings:
                    raise EidosTypeError("wildcard '_' takes no bindings")
            elif pname not in variants:
                raise EidosTypeError(
                    f"'{pname}' is not a variant of enum '{enum_name}'"
                )
            elif pname in covered:
                raise EidosTypeError(
                    f"duplicate match arm for variant '{pname}'"
                )
            else:
                arity = self.variant_arity[pname]
                if len(bindings) != arity:
                    raise EidosTypeError(
                        f"variant '{pname}' binds {arity} value(s), "
                        f"got {len(bindings)}"
                    )
                covered.add(pname)
            self.env = dict(env_before)
            # Bind payloads to the arm variables: the tracked payload types if
            # known, else a conservative binding carrying the container trust.
            if pname != "_":
                payloads = (scrut.variants or {}).get(pname)
                for i, b in enumerate(bindings):
                    if payloads is not None and i < len(payloads):
                        self.env[b] = payloads[i]
                    else:
                        # Untracked payload (e.g. a statically-dead arm): a
                        # type-flexible BOTTOM that carries the scrutinee's trust
                        # (>= any payload's) — sound, and it propagates through
                        # operations instead of tripping a spurious type error.
                        self.env[b] = TypedValue(BOTTOM, scrut.trust,
                                                 confidence=scrut.confidence)
            self._check_block(body, ctx)
            arm_env = self.env if arm_env is None \
                else self._join_envs(arm_env, self.env)
        if arm_env is not None:
            self.env = arm_env
        if not has_wildcard:
            missing = [v for v in variants if v not in covered]
            if missing:
                raise EidosTypeError(
                    f"non-exhaustive match on '{enum_name}': missing "
                    f"{', '.join(missing)} (add the arms or a '_' wildcard)"
                )
        return TypedValue(UNIT, Trusted())

    # --- conditionals and boolean logic --------------------------------

    def _check_Compare(self, node: ast.Compare, ctx: Context) -> TypedValue:
        left = self.check(node.left, ctx)
        right = self.check(node.right, ctx)
        return TypedValue(BOOL, join(left.trust, right.trust),
                          confidence=self._min_conf(left, right))

    def _check_BoolOp(self, node: ast.BoolOp, ctx: Context) -> TypedValue:
        left = self.check(node.left, ctx)
        right = self.check(node.right, ctx)
        return TypedValue(BOOL, join(left.trust, right.trust),
                          confidence=self._min_conf(left, right))

    def _check_Not(self, node: ast.Not, ctx: Context) -> TypedValue:
        operand = self.check(node.operand, ctx)
        return TypedValue(BOOL, operand.trust, confidence=operand.confidence)

    def _check_While(self, node: ast.While, ctx: Context) -> TypedValue:
        # Loop trust fixpoint: a variable can become tainted on a later
        # iteration, so iterate the body's effect on the environment until the
        # trusts stop ascending. The condition and body are re-checked under the
        # converged (worst-case) env, so the confirming iteration rejects a
        # tainted condition or a sink/branch that a later iteration would taint.
        env_in = dict(self.env)
        for _ in range(_MAX_FIXPOINT_ITERS):
            self.env = dict(env_in)
            cond = self.check(node.cond, ctx)
            if isinstance(cond.trust, Tainted):
                raise EidosTypeError(
                    f"cannot loop on tainted data (tainted<{cond.trust.source}>);"
                    f" extract it to a trusted value before using it as a "
                    f"condition"
                )
            for stmt in node.body:
                self.check(stmt, ctx)
            env_next = self._join_envs(env_in, self.env)
            if env_next == env_in:
                self.env = env_in
                return TypedValue(UNIT, Trusted())
            env_in = env_next
        raise EidosTypeError(
            "loop's trust environment did not stabilize — a variable grows "
            "without bound in structure across iterations; refactor so loop "
            "variables keep a fixed shape"
        )

    def _check_If(self, node: ast.If, ctx: Context) -> TypedValue:
        cond = self.check(node.cond, ctx)
        if isinstance(cond.trust, Tainted):
            raise EidosTypeError(
                f"cannot branch on tainted data (tainted<{cond.trust.source}>);"
                f" extract it to a trusted value before using it in a condition"
            )
        # Check each branch from the SAME pre-branch env and join the results:
        # a variable tainted/rebound in either branch carries that effect after
        # the if (only one branch runs, so the outcome is the join of both).
        # Sequential checking would let a safe branch launder a tainting branch.
        env_before = dict(self.env)
        self._check_block(node.then_body, ctx)
        then_env = self.env
        self.env = dict(env_before)
        self._check_block(node.else_body, ctx)
        self.env = self._join_envs(then_env, self.env)
        return TypedValue(UNIT, Trusted())
