"""The bytecode VM must produce the same result as the interpreter."""
from eidos.bytecode import compile_source, run_bytecode
from eidos.runtime import run_source


def _interp(src, **kw):
    r = run_source(src, **kw)
    return r.env, [(t.name, t.args) for t in r.trace]


def _vm(src, sources=None, extractor=None, capabilities=None, domains=None):
    chunks = compile_source(src)
    trace, env = run_bytecode(
        chunks, sources=sources, extractor=extractor,
        capabilities=capabilities, domains=domains)
    return env, trace


def test_arithmetic_and_unary_minus():
    src = "let a = 2 + 3 * 4\nlet b = a - 1\nlet c = -b\n"
    assert _vm(src)[0] == _interp(src)[0] == {"a": 14, "b": 13, "c": -13}


def test_recursion():
    src = "fn fact(n) { if n == 0 { return 1 } else { return n * fact(n - 1) } }\nlet f = fact(6)\n"
    assert _vm(src)[0]["f"] == _interp(src)[0]["f"] == 720


def test_while_loop_and_reassignment():
    src = "let t = 0\nlet i = 0\nwhile i < 10 { t = t + i  i = i + 1 }\n"
    assert _vm(src)[0] == _interp(src)[0]
    assert _vm(src)[0]["t"] == 45


def test_effect_trace():
    caps = {"log": lambda a: None}
    src = "grant log\nlet x = 7\nprivileged { log(x + x) }\n"
    assert (_vm(src, capabilities=caps)[1]
            == _interp(src, capabilities=caps)[1] == [("log", (14,))])


def test_extract_then_effect():
    src = ("grant send\ntype Cmd = A | B\nlet d = fetch<web>\n"
           "quarantined { let v = extract<Cmd>(d) }\nprivileged { send(v) }\n")
    kw = dict(sources={"web": "x"}, extractor=lambda t, d: "A",
              capabilities={"send": lambda a: None})
    assert _vm(src, **kw)[1] == _interp(src, **kw)[1] == [("send", ("A",))]


def test_lists_and_index():
    src = "let xs = [10, 20, 30]\nlet a = xs[0] + xs[2]\nlet b = len(xs)\n"
    assert _vm(src)[0] == _interp(src)[0] == {"xs": [10, 20, 30], "a": 40, "b": 3}


def test_higher_order_stdlib_via_vm():
    caps = {"log": lambda a: None}
    src = ("import lists\ngrant log\nfn dbl(x) { return x + x }\n"
           "let s = sum(map(dbl, [1, 2, 3]))\nprivileged { log(s) }\n")
    assert (_vm(src, capabilities=caps)[1]
            == _interp(src, capabilities=caps)[1] == [("log", (12,))])


def test_match_and_payload_variants():
    caps = {"log": lambda a: None}
    src = ("grant log\ntype Result = Ok(v) | Err(e)\n"
           "fn safe(n) { if n == 0 { return Err(\"bad\") } else { return Ok(n) } }\n"
           "let r = safe(7)\n"
           "privileged { match r { Ok(v) => { log(v) } Err(e) => { log(e) } } }\n")
    assert (_vm(src, capabilities=caps)[1]
            == _interp(src, capabilities=caps)[1] == [("log", (7,))])


def test_records_and_lvalue():
    src = ("let r = {a: 1, b: 2}\nr.a = 9\n"
           "let xs = [1, 2, 3]\nxs[1] = 8\nlet t = r.a + xs[1]\n")
    assert _vm(src)[0] == _interp(src)[0]
    assert _vm(src)[0]["t"] == 17
