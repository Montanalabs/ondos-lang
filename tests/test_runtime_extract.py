import pytest

from eidos import ast
from eidos.types import STR, one_of
from eidos.runtime import run, EidosRuntimeError


def _prog():
    return [
        ast.Let("p", ast.TaintSource("web", STR)),
        ast.Let("id", ast.Extract(one_of("FileId"), ast.Var("p"))),
    ]


def test_extract_calls_extractor_with_typename_and_data():
    calls = []

    def extractor(type_name, data):
        calls.append((type_name, data))
        return ("EXTRACTED", type_name)

    r = run(_prog(), sources={"web": "raw"}, extractor=extractor)
    assert calls == [("FileId", "raw")]
    assert r.env["id"] == ("EXTRACTED", "FileId")


def test_swapping_extractor_changes_result():
    r1 = run(_prog(), sources={"web": "x"}, extractor=lambda t, d: 1)
    r2 = run(_prog(), sources={"web": "x"}, extractor=lambda t, d: 2)
    assert r1.env["id"] == 1
    assert r2.env["id"] == 2


def test_extract_without_extractor_raises():
    with pytest.raises(EidosRuntimeError):
        run(_prog(), sources={"web": "x"})  # no extractor provided
