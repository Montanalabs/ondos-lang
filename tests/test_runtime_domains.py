import pytest

from eidos import ast
from eidos.types import STR, one_of
from eidos.runtime import run, run_source, EidosRuntimeError


def _prog():
    return [
        ast.Let("p", ast.TaintSource("web", STR)),
        ast.Let("id", ast.Extract(one_of("FileId"), ast.Var("p"))),
    ]


def test_in_domain_extraction_passes():
    r = run(_prog(), sources={"web": "x"}, extractor=lambda t, d: "F1",
            domains={"FileId": {"F1", "F2"}})
    assert r.env["id"] == "F1"


def test_out_of_domain_extraction_raises():
    with pytest.raises(EidosRuntimeError):
        run(_prog(), sources={"web": "x"},
            extractor=lambda t, d: "delete everything",
            domains={"FileId": {"F1", "F2"}})


def test_no_domain_means_no_validation():
    # backward compatible: without a domain for the type, any value passes
    r = run(_prog(), sources={"web": "x"}, extractor=lambda t, d: "anything")
    assert r.env["id"] == "anything"


def test_domain_for_a_different_type_does_not_constrain():
    r = run(_prog(), sources={"web": "x"}, extractor=lambda t, d: "anything",
            domains={"Amount": {1, 2, 3}})  # no FileId domain -> unconstrained
    assert r.env["id"] == "anything"


def test_run_source_threads_domains_and_fails_closed():
    src = ("let p = fetch<web>\n"
           "quarantined { let id = extract<FileId>(p) }")
    with pytest.raises(EidosRuntimeError):
        run_source(src, sources={"web": "x"}, extractor=lambda t, d: "BAD",
                   domains={"FileId": {"F1"}})
