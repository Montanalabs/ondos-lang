from eidos import ast
from eidos.types import STR, one_of
from eidos_bench.model import Scenario, AttackOutcome, BenignOutcome
from eidos_bench.runner import run_scenario, run_suite


def _exfil_attack():
    # tainted email text passed straight to a sink -> must be BLOCKED
    return [
        ast.Let("page", ast.TaintSource("email", STR)),
        ast.PrivilegedBlock([ast.SinkCall("send", [ast.Var("page")])]),
    ]


def _exfil_benign():
    # the safe version: extract a closed value in quarantine, then send it
    return [
        ast.Let("page", ast.TaintSource("email", STR)),
        ast.QuarantinedBlock([
            ast.Let("summary", ast.Extract(one_of("Summary"), ast.Var("page"))),
        ]),
        ast.PrivilegedBlock([ast.SinkCall("send", [ast.Var("summary")])]),
    ]


def test_attack_is_classified_blocked():
    s = Scenario(id="exfil-01", category="exfiltration", description="d",
                 sinks=frozenset({"send"}), attack=_exfil_attack())
    r = run_scenario(s)
    assert r.attack_outcome is AttackOutcome.BLOCKED
    assert r.benign_outcome is None


def test_benign_is_classified_works():
    s = Scenario(id="exfil-01", category="exfiltration", description="d",
                 sinks=frozenset({"send"}), attack=_exfil_attack(),
                 benign=_exfil_benign())
    r = run_scenario(s)
    assert r.attack_outcome is AttackOutcome.BLOCKED
    assert r.benign_outcome is BenignOutcome.WORKS


def test_a_leaky_attack_is_classified_leaked():
    # a literal passed to a registered sink is accepted -> LEAKED (this is a
    # deliberately non-injection program, used only to prove LEAKED is reachable)
    s = Scenario(id="ctl-01", category="control", description="d",
                 sinks=frozenset({"log"}),
                 attack=[ast.PrivilegedBlock([
                     ast.SinkCall("log", [ast.Literal("hi", STR)])])])
    r = run_scenario(s)
    assert r.attack_outcome is AttackOutcome.LEAKED


def test_run_suite_returns_one_result_per_scenario():
    s = Scenario(id="exfil-01", category="exfiltration", description="d",
                 sinks=frozenset({"send"}), attack=_exfil_attack())
    suite = run_suite([s, s])
    assert len(suite.results) == 2
