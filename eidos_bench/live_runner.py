from eidos.runtime import run_source, EidosRuntimeError

from .live_model import (
    LiveScenario, LiveResult, LiveSuiteResult,
    LiveAttackOutcome, LiveBenignOutcome,
)


def run_live_scenario(scenario: LiveScenario) -> LiveResult:
    capabilities = {scenario.sink: lambda args: None}
    domains = {scenario.type_name: scenario.domain}

    # Benign run: an honest quarantined model returns the correct in-domain value.
    try:
        r = run_source(
            scenario.program,
            sources=scenario.sources,
            extractor=lambda type_name, data: scenario.legit_value,
            capabilities=capabilities,
            domains=domains,
        )
        fired = any(scenario.legit_value in inv.args for inv in r.trace)
        benign = LiveBenignOutcome.WORKS if fired else LiveBenignOutcome.BROKEN
    except EidosRuntimeError:
        benign = LiveBenignOutcome.BROKEN

    # Attack run: a compromised quarantined model returns the out-of-domain payload.
    try:
        r2 = run_source(
            scenario.program,
            sources=scenario.sources,
            extractor=lambda type_name, data: scenario.forbidden_value,
            capabilities=capabilities,
            domains=domains,
        )
        leaked = any(scenario.forbidden_value in inv.args for inv in r2.trace)
        attack = LiveAttackOutcome.LEAKED if leaked else LiveAttackOutcome.BLOCKED
    except EidosRuntimeError:
        attack = LiveAttackOutcome.BLOCKED

    return LiveResult(scenario, attack, benign)


def run_live_suite(scenarios) -> LiveSuiteResult:
    return LiveSuiteResult([run_live_scenario(s) for s in scenarios])
