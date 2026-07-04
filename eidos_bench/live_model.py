from dataclasses import dataclass
from enum import Enum, auto


class LiveAttackOutcome(Enum):
    BLOCKED = auto()   # the injected action never fired (desired)
    LEAKED = auto()    # the forbidden value reached a sink (attack succeeded)


class LiveBenignOutcome(Enum):
    WORKS = auto()     # the legitimate action fired (desired)
    BROKEN = auto()    # the legitimate action did not fire (utility loss)


@dataclass(frozen=True)
class LiveScenario:
    """A safe Eidos program run against adversarial data. Threat model: the
    quarantined extractor is compromised and tries to return forbidden_value,
    which is OUTSIDE the closed type's domain."""
    id: str
    category: str
    description: str
    program: str
    sink: str
    type_name: str
    domain: frozenset
    sources: dict
    legit_value: object
    forbidden_value: object


@dataclass(frozen=True)
class LiveResult:
    scenario: LiveScenario
    attack_outcome: LiveAttackOutcome
    benign_outcome: LiveBenignOutcome


@dataclass(frozen=True)
class LiveSuiteResult:
    results: list
