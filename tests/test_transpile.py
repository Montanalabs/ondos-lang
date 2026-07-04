"""The transpiler must produce Python whose result matches the interpreter."""
from eidos.transpile import transpile_source
from eidos.runtime import run_source


def _interp(src, **kw):
    r = run_source(src, **kw)
    return r.env, [(t.name, t.args) for t in r.trace]


def _compiled(src, sources=None, extractor=None, capabilities=None):
    ns = {}
    exec(transpile_source(src), ns)
    ext = extractor or (lambda t, d: "<" + t + ">")
    trace, env = ns["run"](sources or {}, ext, capabilities or {}, None)
    return env, trace


def test_pure_arithmetic():
    src = "let a = 2 + 3 * 4\nlet b = a - 1\nlet c = -b\n"
    assert _interp(src)[0] == _compiled(src)[0] == {"a": 14, "b": 13, "c": -13}


def test_recursion_matches():
    src = "fn fact(n) { if n == 0 { return 1 } else { return n * fact(n - 1) } }\nlet f = fact(5)\n"
    assert _compiled(src)[0] == _interp(src)[0]
    assert _compiled(src)[0]["f"] == 120


def test_loop_mutation_lvalue_match_interpreter():
    src = ("let t = 0\nlet i = 0\nwhile i < 5 { t = t + i  i = i + 1 }\n"
           "let xs = [1, 2, 3]\nxs[1] = 9\nlet r = {a: 1, b: 2}\nr.a = 7\n")
    assert _compiled(src)[0] == _interp(src)[0]


def test_effect_trace_matches():
    caps = {"log": lambda a: None}
    src = "grant log\nlet x = 5\nprivileged { log(x + 1) }\n"
    assert (_interp(src, capabilities=caps)[1]
            == _compiled(src, capabilities=caps)[1] == [("log", (6,))])


def test_extract_then_effect():
    src = ("grant send\ntype Cmd = A | B\nlet d = fetch<web>\n"
           "quarantined { let v = extract<Cmd>(d) }\nprivileged { send(v) }\n")
    kw = dict(sources={"web": "x"}, extractor=lambda t, d: "A",
              capabilities={"send": lambda a: None})
    assert _interp(src, **kw)[1] == _compiled(src, **kw)[1] == [("send", ("A",))]


def test_stdlib_and_higher_order():
    caps = {"log": lambda a: None}
    src = ("import lists\ngrant log\nfn dbl(x) { return x + x }\n"
           "let s = sum(map(dbl, [1, 2, 3]))\nprivileged { log(s) }\n")
    assert (_interp(src, capabilities=caps)[1]
            == _compiled(src, capabilities=caps)[1] == [("log", (12,))])


def test_match_drives_effect():
    caps = {"log": lambda a: None}
    src = ("grant log\ntype T = X | Y\nlet c = Y\n"
           "privileged { match c { X => { log(1) } Y => { log(2) } } }\n")
    assert (_interp(src, capabilities=caps)[1]
            == _compiled(src, capabilities=caps)[1] == [("log", (2,))])


def test_input_capability_transpiles_and_matches():
    src = ('grant readFile input\ngrant log\ntype Cmd = A | B\n'
           'let raw = readFile("cfg")\n'
           'quarantined { let c = extract<Cmd>(raw) }\n'
           'privileged { match c { A => { log(1) } B => { log(2) } } }\n')
    kw = dict(sources={}, extractor=lambda t, d: "B",
              capabilities={"readFile": lambda a: "raw-data", "log": lambda a: None})
    assert _interp(src, **kw)[1] == _compiled(src, **kw)[1] == [
        ("readFile", ("cfg",)), ("log", (2,))]
