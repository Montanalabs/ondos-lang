"""Stage 6 phase 2: a bytecode compiler + stack VM.

A *checked* Eidos program compiles to per-function instruction chunks; a small
stack machine executes them, producing the same observable behaviour (final env
+ effect trace) as the tree-walking interpreter. Closer to true native codegen
than the Python transpiler — the same instruction stream a machine-code backend
would lower.

Core-scoped (like the transpiler's first cut): arithmetic, comparison, boolean
ops, if/while (via jumps), functions (call/return + recursion), let/assign,
effects, fetch/extract, builtins, lists/index. Deferred: match/payload variants,
records/maps, first-class functions, lvalue index/field assignment.
"""
from . import ast
from .builtins import BUILTINS


class BytecodeError(Exception):
    pass


class _Enum:
    __slots__ = ("tag", "payloads")

    def __init__(self, tag, payloads):
        self.tag = tag
        self.payloads = payloads

    def __eq__(self, other):
        return (isinstance(other, _Enum) and other.tag == self.tag
                and other.payloads == self.payloads)


class _FnRef:
    """A first-class callable value: a name resolved at the call site to a user
    function, builtin, or capability."""
    __slots__ = ("name",)

    def __init__(self, name):
        self.name = name


class Compiler:
    def __init__(self, sinks=(), inputs=(), variants=None):
        self.chunks = {}  # fn name -> {"instrs": [...], "params": [...]}; "" = top
        self.sinks = set(sinks)
        self.inputs = set(inputs)
        self.variants = dict(variants or {})  # variant name -> arity
        self.nullary = {v for v, a in self.variants.items() if a == 0}
        self._tmp = 0

    def compile(self, body) -> dict:
        # Two passes: register every function name first, so recursive and
        # forward calls resolve to CALL (not a mis-typed EFFECT).
        for node in body:
            if isinstance(node, ast.FnDef):
                self.chunks[node.name] = {"instrs": [], "params": node.params}
        for node in body:
            if isinstance(node, ast.FnDef):
                self.chunks[node.name]["instrs"] = self._compile_body(
                    node.body, is_fn=True)
        top = []
        for node in body:
            if not isinstance(node, (ast.FnDef, ast.TypeDef)):
                self._stmt(node, top)
        self.chunks[""] = {"instrs": top, "params": []}
        return self.chunks

    def _compile_body(self, body, is_fn):
        out = []
        for stmt in body:
            self._stmt(stmt, out)
        if is_fn:
            out.append(("PUSH", None))
            out.append(("RET",))
        return out

    # --- statements ----------------------------------------------------

    def _stmt(self, node, out):
        t = type(node).__name__
        if t == "Let":
            self._expr(node.value, out)
            out.append(("STORE", node.name))
        elif t == "Assign":
            tgt = node.target
            if isinstance(tgt, ast.Var):
                self._expr(node.value, out)
                out.append(("STORE", tgt.name))
            elif isinstance(tgt, ast.Index):  # xs[i] = v  (copy-on-write)
                out.append(("LOAD", tgt.container.name))
                self._expr(tgt.index, out)
                self._expr(node.value, out)
                out.append(("SETINDEX", tgt.container.name))
            elif isinstance(tgt, ast.Field):  # r.f = v  (copy-on-write)
                out.append(("LOAD", tgt.record.name))
                self._expr(node.value, out)
                out.append(("SETFIELD", tgt.record.name, tgt.name))
        elif t == "Return":
            self._expr(node.value, out)
            out.append(("RET",))
        elif t == "If":
            self._expr(node.cond, out)
            jf = self._emit(out, ["JFALSE", None])
            for s in node.then_body:
                self._stmt(s, out)
            jend = self._emit(out, ["JUMP", None])
            out[jf][1] = len(out)
            for s in node.else_body:
                self._stmt(s, out)
            out[jend][1] = len(out)
        elif t == "While":
            start = len(out)
            self._expr(node.cond, out)
            jf = self._emit(out, ["JFALSE", None])
            for s in node.body:
                self._stmt(s, out)
            out.append(("JUMP", start))
            out[jf][1] = len(out)
        elif t in ("PrivilegedBlock", "QuarantinedBlock", "CommitBlock",
                   "UsingBlock"):
            for s in node.body:
                self._stmt(s, out)
        elif t == "Match":
            self._match(node, out)
        elif t in ("FnDef", "TypeDef"):
            pass
        else:  # an expression statement (e.g. a bare effect call)
            self._expr(node, out)
            out.append(("POP",))

    @staticmethod
    def _emit(out, instr):
        out.append(instr)
        return len(out) - 1

    def _match(self, node, out):
        # Store the scrutinee in a temp (a `__`-prefixed local, filtered out of
        # the returned env), then a linear tag-compare/bind/body per arm.
        tmp = f"__m{self._tmp}"
        self._tmp += 1
        self._expr(node.scrutinee, out)
        out.append(("STORE", tmp))
        end_jumps = []
        for pname, bindings, body in node.arms:
            if pname == "_":
                for s in body:
                    self._stmt(s, out)
                break
            out.append(("LOAD", tmp))
            out.append(("TAG",))
            out.append(("PUSH", pname))
            out.append(("BINOP", "=="))
            jf = self._emit(out, ["JFALSE", None])
            for i, b in enumerate(bindings):
                out.append(("LOAD", tmp))
                out.append(("PAYLOAD", i))
                out.append(("STORE", b))
            for s in body:
                self._stmt(s, out)
            end_jumps.append(self._emit(out, ["JUMP", None]))
            out[jf][1] = len(out)
        end = len(out)
        for j in end_jumps:
            out[j][1] = end

    # --- expressions ---------------------------------------------------

    def _expr(self, node, out):
        t = type(node).__name__
        if t == "Literal":
            out.append(("PUSH", node.value))
        elif t == "Var":
            if (node.name in self.chunks or node.name in BUILTINS
                    or node.name in self.sinks or node.name in self.inputs):
                out.append(("PUSHFN", node.name))     # first-class callable ref
            elif node.name in self.nullary:
                out.append(("PUSH", node.name))       # nullary variant value
            else:
                out.append(("LOAD", node.name))
        elif t == "Combine":
            self._expr(node.left, out)
            self._expr(node.right, out)
            out.append(("BINOP", "+"))
        elif t in ("Arith", "Compare"):
            self._expr(node.left, out)
            self._expr(node.right, out)
            out.append(("BINOP", node.op))
        elif t == "BoolOp":
            self._expr(node.left, out)
            self._expr(node.right, out)
            out.append(("BINOP", node.op))
        elif t == "Not":
            self._expr(node.operand, out)
            out.append(("NOT",))
        elif t == "ListLit":
            for e in node.elements:
                self._expr(e, out)
            out.append(("MAKELIST", len(node.elements)))
        elif t == "Index":
            self._expr(node.container, out)
            self._expr(node.index, out)
            out.append(("INDEX",))
        elif t == "RecordLit":
            names = []
            for name, value in node.fields:
                self._expr(value, out)
                names.append(name)
            out.append(("MAKEREC", tuple(names)))
        elif t == "MapLit":
            for k, v in node.entries:
                self._expr(k, out)
                self._expr(v, out)
            out.append(("MAKEMAP", len(node.entries)))
        elif t == "Field":
            self._expr(node.record, out)
            out.append(("FIELD", node.name))
        elif t == "TaintSource":
            out.append(("FETCH", node.source))
        elif t == "Extract":
            self._expr(node.source, out)
            out.append(("EXTRACT", node.target_type.name))
        elif t == "SinkCall":
            for a in node.args:
                self._expr(a, out)
            n = len(node.args)
            if node.name in BUILTINS:
                out.append(("BUILTIN", node.name, n))
            elif node.name in self.chunks:
                out.append(("CALL", node.name, n))
            elif node.name in self.variants:
                out.append(("MAKEENUM", node.name, n))
            elif node.name in self.sinks or node.name in self.inputs:
                out.append(("EFFECT", node.name, n))
            else:  # indirect call through a variable holding a callable
                out.append(("LOAD", node.name))
                out.append(("CALLV", n))
        else:
            raise BytecodeError(f"bytecode backend: unexpected {t}")


_BINOPS = {
    "-": lambda a, b: a - b, "*": lambda a, b: a * b,
    "==": lambda a, b: a == b, "!=": lambda a, b: a != b,
    "<": lambda a, b: a < b, ">": lambda a, b: a > b,
    "<=": lambda a, b: a <= b, ">=": lambda a, b: a >= b,
    "and": lambda a, b: b if a else a, "or": lambda a, b: a if a else b,
}


def _binop(op, a, b):
    if op == "+":
        return a + b if isinstance(a, int) and isinstance(b, int) \
            else str(a) + str(b)
    return _BINOPS[op](a, b)


class VM:
    def __init__(self, chunks, sources, extractor, capabilities, domains,
                 inputs):
        self.chunks = chunks
        self.sources = sources
        self.extractor = extractor
        self.capabilities = capabilities
        self.domains = domains
        self.inputs = inputs
        self.trace = []

    def run(self):
        env = {}
        self._exec("", env)
        # `__`-prefixed locals are compiler temps (match scrutinees) — not env.
        return self.trace, {k: v for k, v in env.items()
                            if not k.startswith("__")}

    def _exec(self, chunk_name, locals_):
        instrs = self.chunks[chunk_name]["instrs"]
        stack = []
        ip = 0
        n = len(instrs)
        while ip < n:
            instr = instrs[ip]
            op = instr[0]
            ip += 1
            if op == "PUSH":
                stack.append(instr[1])
            elif op == "LOAD":
                stack.append(locals_[instr[1]])
            elif op == "STORE":
                locals_[instr[1]] = stack.pop()
            elif op == "BINOP":
                b = stack.pop()
                a = stack.pop()
                stack.append(_binop(instr[1], a, b))
            elif op == "NOT":
                stack.append(not stack.pop())
            elif op == "JUMP":
                ip = instr[1]
            elif op == "JFALSE":
                if not stack.pop():
                    ip = instr[1]
            elif op == "RET":
                return stack.pop()
            elif op == "POP":
                stack.pop()
            elif op == "MAKELIST":
                k = instr[1]
                items = stack[len(stack) - k:]
                del stack[len(stack) - k:]
                stack.append(items)
            elif op == "INDEX":
                idx = stack.pop()
                stack.append(stack.pop()[idx])
            elif op == "FETCH":
                stack.append(self.sources[instr[1]])
            elif op == "EXTRACT":
                data = stack.pop()
                value = self.extractor(instr[1], data)
                dom = self.domains.get(instr[1])
                if dom is not None and value not in dom:
                    raise BytecodeError("extract output outside the domain")
                stack.append(value)
            elif op in ("CALL", "BUILTIN", "EFFECT"):
                name, argc = instr[1], instr[2]
                args = stack[len(stack) - argc:]
                del stack[len(stack) - argc:]
                if op == "BUILTIN":
                    stack.append(BUILTINS[name].impl(args))
                elif op == "CALL":
                    stack.append(self._exec(name, dict(zip(
                        self.chunks[name]["params"], args))))
                else:  # EFFECT (or input capability)
                    result = self.capabilities[name](args)
                    self.trace.append((name, tuple(args)))
                    stack.append(result)
            elif op == "PUSHFN":
                stack.append(_FnRef(instr[1]))
            elif op == "CALLV":
                argc = instr[1]
                fn = stack.pop()
                args = stack[len(stack) - argc:]
                del stack[len(stack) - argc:]
                name = fn.name if isinstance(fn, _FnRef) else fn
                if name in self.chunks:
                    stack.append(self._exec(name, dict(zip(
                        self.chunks[name]["params"], args))))
                elif name in BUILTINS:
                    stack.append(BUILTINS[name].impl(args))
                else:
                    result = self.capabilities[name](args)
                    self.trace.append((name, tuple(args)))
                    stack.append(result)
            elif op == "MAKEENUM":
                tag, argc = instr[1], instr[2]
                args = stack[len(stack) - argc:]
                del stack[len(stack) - argc:]
                stack.append(_Enum(tag, args))
            elif op == "MAKEREC":
                names = instr[1]
                k = len(names)
                vals = stack[len(stack) - k:]
                del stack[len(stack) - k:]
                stack.append(dict(zip(names, vals)))
            elif op == "MAKEMAP":
                k = instr[1]
                flat = stack[len(stack) - 2 * k:]
                del stack[len(stack) - 2 * k:]
                stack.append({flat[i]: flat[i + 1] for i in range(0, 2 * k, 2)})
            elif op == "FIELD":
                stack.append(stack.pop()[instr[1]])
            elif op == "SETINDEX":
                value = stack.pop()
                index = stack.pop()
                container = stack.pop()
                new = dict(container) if isinstance(container, dict) \
                    else list(container)
                new[index] = value
                locals_[instr[1]] = new
            elif op == "SETFIELD":
                value = stack.pop()
                record = dict(stack.pop())
                record[instr[2]] = value
                locals_[instr[1]] = record
            elif op == "TAG":
                v = stack.pop()
                stack.append(v.tag if isinstance(v, _Enum) else v)
            elif op == "PAYLOAD":
                stack.append(stack.pop().payloads[instr[1]])
            else:
                raise BytecodeError(f"unknown opcode {op}")
        return None


def compile_source(src, *, resolver=None) -> dict:
    from .parser import parse, check_source
    from .modules import load_imports
    check_source(src, resolver=resolver)  # safety proven before codegen
    program = parse(src)
    body = load_imports(program, resolver) + program.body
    variants = {}
    for node in body:
        if isinstance(node, ast.TypeDef):
            for v, params in node.variants:
                variants[v] = len(params)
    return Compiler(program.sinks, program.inputs, variants).compile(body)


def run_bytecode(chunks, *, sources=None, extractor=None, capabilities=None,
                 domains=None, inputs=None):
    return VM(chunks, sources or {}, extractor or (lambda t, d: d),
              capabilities or {}, domains or {}, inputs or set()).run()
