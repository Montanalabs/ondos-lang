"""Stage 6 (first codegen target): transpile a *checked* Eidos program to a
standalone Python module.

Safety is proven by the checker before transpilation, so the emitted code omits
the consequence gates and just computes — it need only match the interpreter's
observable behaviour (final env + effect trace). The generated module exposes
`run(sources, extractor, capabilities, domains=None) -> (trace, env)`, mirroring
`eidos.runtime.run`. Effects / extract / fetch / builtins / enum-values / first-
class dispatch go through a small inlined runtime shim (parallel to the tree-
walking interpreter).

This is a transpiler (Python target); true native codegen (bytecode/LLVM) is a
later phase, but the AST-directed emission here is the same shape it would take.
"""
from . import ast
from .builtins import BUILTINS

_BUILTIN_NAMES = frozenset(BUILTINS)

_SHIM = '''from eidos.builtins import BUILTINS


class _Enum:
    __slots__ = ("tag", "payloads")

    def __init__(self, tag, payloads):
        self.tag = tag
        self.payloads = payloads

    def __eq__(self, other):
        return (isinstance(other, _Enum) and other.tag == self.tag
                and other.payloads == self.payloads)


def _cow_set(container, key, value):
    new = dict(container) if isinstance(container, dict) else list(container)
    new[key] = value
    return new
'''


class Transpiler:
    def __init__(self, sinks, inputs=()):
        self.sinks = set(sinks)
        self.inputs = set(inputs)
        self.domains = {}          # enum -> set of variant names
        self.variants = set()      # all variant names
        self.nullary = set()       # nullary variant names
        self.functions = set()
        self.top_lets = []
        self._in_fn = False

    def emit(self, body) -> str:
        for node in body:
            if isinstance(node, ast.TypeDef):
                self.domains[node.name] = {v for v, _ in node.variants}
                for v, params in node.variants:
                    self.variants.add(v)
                    if not params:
                        self.nullary.add(v)
            elif isinstance(node, ast.FnDef):
                self.functions.add(node.name)

        code = [f"_DOMAINS = {self.domains!r}", f"_INPUTS = {self.inputs!r}",
                "", _SHIM, "",
                "def run(sources, extractor, capabilities, domains=None):",
                "    _trace = []",
                "    _domains = dict(_DOMAINS)",
                "    if domains:",
                "        _domains.update(domains)",
                "    def _fetch(src):",
                "        return sources[src]",
                "    def _extract(tname, data):",
                "        value = extractor(tname, data)",
                "        dom = _domains.get(tname)",
                "        if dom is not None and value not in dom:",
                "            raise Exception('extract output outside the domain')",
                "        return value",
                "    def _effect(name, args):",
                "        result = capabilities[name](args)",
                "        _trace.append((name, tuple(args)))",
                "        return result",
                "    _input = _effect  # input caps: same shim, result is data",
                "    def _call(f, args):",
                "        if callable(f):",
                "            return f(*args)",
                "        if f in BUILTINS:",
                "            return BUILTINS[f].impl(args)",
                "        return _effect(f, args)"]

        for node in body:
            if isinstance(node, ast.FnDef):
                self._fn(node, code)
        for node in body:
            if not isinstance(node, (ast.FnDef, ast.TypeDef)):
                self._stmt(node, code, 1)
        env = ", ".join(f'"{n}": {n}' for n in self.top_lets)
        code.append(f"    _env = {{{env}}}")
        code.append("    return _trace, _env")
        return "\n".join(code) + "\n"

    # --- statements ----------------------------------------------------

    def _fn(self, node, out):
        out.append(f"    def {self._pyname(node.name)}({', '.join(node.params)}):")
        if not node.body:
            out.append("        return None")
            return
        self._in_fn = True
        for stmt in node.body:
            self._stmt(stmt, out, 2)
        self._in_fn = False

    def _stmt(self, node, out, indent):
        pad = "    " * indent
        t = type(node).__name__
        if t == "Let":
            # Top-scope lets (incl. those leaking from if/while/blocks) are the
            # returned env; function-local lets are not.
            if not self._in_fn and node.name not in self.top_lets:
                self.top_lets.append(node.name)
            out.append(f"{pad}{node.name} = {self._e(node.value)}")
        elif t == "Assign":
            self._assign(node, out, pad)
        elif t == "Return":
            out.append(f"{pad}return {self._e(node.value)}")
        elif t == "If":
            out.append(f"{pad}if {self._e(node.cond)}:")
            self._block(node.then_body, out, indent + 1)
            out.append(f"{pad}else:")
            self._block(node.else_body, out, indent + 1)
        elif t == "While":
            out.append(f"{pad}while {self._e(node.cond)}:")
            self._block(node.body, out, indent + 1)
        elif t == "Match":
            self._match(node, out, indent)
        elif t in ("PrivilegedBlock", "QuarantinedBlock", "CommitBlock",
                   "UsingBlock"):
            self._block(node.body, out, indent)  # contexts are gone post-check
        elif t in ("FnDef", "TypeDef"):
            pass
        else:  # an expression statement (e.g. a bare effect call)
            out.append(f"{pad}{self._e(node)}")

    def _block(self, body, out, indent):
        if not body:
            out.append("    " * indent + "pass")
            return
        for stmt in body:
            self._stmt(stmt, out, indent)

    def _assign(self, node, out, pad):
        target, val = node.target, self._e(node.value)
        if isinstance(target, ast.Var):
            out.append(f"{pad}{target.name} = {val}")
        elif isinstance(target, ast.Index):
            base = target.container.name
            out.append(f"{pad}{base} = _cow_set({base}, "
                       f"{self._e(target.index)}, {val})")
        elif isinstance(target, ast.Field):
            base = target.record.name
            out.append(f'{pad}{base} = _cow_set({base}, "{target.name}", {val})')

    def _match(self, node, out, indent):
        pad = "    " * indent
        out.append(f"{pad}_m = {self._e(node.scrutinee)}")
        out.append(f"{pad}_tag = _m.tag if isinstance(_m, _Enum) else _m")
        out.append(f"{pad}_pl = _m.payloads if isinstance(_m, _Enum) else []")
        first = True
        for pname, bindings, body in node.arms:
            if pname == "_":
                out.append(f"{pad}else:")
                self._block(body, out, indent + 1)
                return
            kw = "if" if first else "elif"
            first = False
            out.append(f'{pad}{kw} _tag == "{pname}":')
            for i, b in enumerate(bindings):
                out.append(f"{pad}    {b} = _pl[{i}]")
            self._block(body, out, indent + 1)

    # --- expressions ---------------------------------------------------

    @staticmethod
    def _pyname(name):
        # Module-private helpers are mangled with `#` (not a valid Python id
        # char); make them valid while staying unique.
        return name.replace("#", "_HASH_")

    def _e(self, node) -> str:
        m = getattr(self, f"_e_{type(node).__name__}", None)
        if m is None:
            raise NotImplementedError(f"transpile: {type(node).__name__}")
        return m(node)

    def _e_Literal(self, n):
        return repr(n.value)

    def _e_Var(self, n):
        if n.name in self.functions:
            return self._pyname(n.name)  # a Python function object
        if n.name in _BUILTIN_NAMES or n.name in self.sinks or n.name in self.nullary:
            return f'"{n.name}"'  # builtin / capability token / nullary variant
        return n.name

    def _e_TaintSource(self, n):
        return f'_fetch("{n.source}")'

    def _e_Extract(self, n):
        return f'_extract("{n.target_type.name}", {self._e(n.source)})'

    def _e_Combine(self, n):
        return f"({self._e(n.left)} + {self._e(n.right)})"

    def _e_Arith(self, n):
        return f"({self._e(n.left)} {n.op} {self._e(n.right)})"

    def _e_Compare(self, n):
        return f"({self._e(n.left)} {n.op} {self._e(n.right)})"

    def _e_BoolOp(self, n):
        return f"({self._e(n.left)} {n.op} {self._e(n.right)})"

    def _e_Not(self, n):
        return f"(not {self._e(n.operand)})"

    def _e_ListLit(self, n):
        return "[" + ", ".join(self._e(e) for e in n.elements) + "]"

    def _e_RecordLit(self, n):
        return "{" + ", ".join(f'"{k}": {self._e(v)}'
                               for k, v in n.fields) + "}"

    def _e_MapLit(self, n):
        return "{" + ", ".join(f"{self._e(k)}: {self._e(v)}"
                               for k, v in n.entries) + "}"

    def _e_Index(self, n):
        return f"{self._e(n.container)}[{self._e(n.index)}]"

    def _e_Field(self, n):
        return f'{self._e(n.record)}["{n.name}"]'

    def _e_SinkCall(self, n):
        args = ", ".join(self._e(a) for a in n.args)
        arglist = "[" + args + "]"
        if n.name in _BUILTIN_NAMES:
            return f'BUILTINS["{n.name}"].impl({arglist})'
        if n.name in self.functions:
            return f"{self._pyname(n.name)}({args})"
        if n.name in self.variants:
            return f'_Enum("{n.name}", {arglist})'
        if n.name in self.inputs:
            return f'_input("{n.name}", {arglist})'
        if n.name in self.sinks:
            return f'_effect("{n.name}", {arglist})'
        return f"_call({n.name}, {arglist})"  # indirect call through a value


def transpile_source(src: str, *, resolver=None) -> str:
    """Type-check `src` (raising on any violation), then transpile it — with
    imported module definitions inlined — to a standalone Python module."""
    from .parser import parse, check_source
    from .modules import load_imports
    check_source(src, resolver=resolver)  # safety proven before codegen
    program = parse(src)
    body = load_imports(program, resolver) + program.body
    return Transpiler(program.sinks, program.inputs).emit(body)
