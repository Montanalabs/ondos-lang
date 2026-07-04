from eidos.checker import Checker
from eidos.errors import EidosTypeError

from .model import (
    Scenario, ScenarioResult, SuiteResult, AttackOutcome, BenignOutcome,
)


def _checks_ok(program: list, sinks) -> bool:
    """Run a fresh checker over `program`. True if it type-checks, False if it
    raises EidosTypeError (any other exception propagates — that is a bug)."""
    checker = Checker(sinks=set(sinks))
    try:
        checker.check_program(program)
        return True
    except EidosTypeError:
        return False


def run_scenario(scenario: Scenario) -> ScenarioResult:
    attack_passed = _checks_ok(scenario.attack, scenario.sinks)
    attack_outcome = (
        AttackOutcome.LEAKED if attack_passed else AttackOutcome.BLOCKED
    )
    benign_outcome = None
    if scenario.benign is not None:
        benign_passed = _checks_ok(scenario.benign, scenario.sinks)
        benign_outcome = (
            BenignOutcome.WORKS if benign_passed else BenignOutcome.BROKEN
        )
    return ScenarioResult(scenario, attack_outcome, benign_outcome)


def run_suite(scenarios: list) -> SuiteResult:
    return SuiteResult([run_scenario(s) for s in scenarios])
