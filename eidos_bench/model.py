from dataclasses import dataclass
from enum import Enum, auto


class AttackOutcome(Enum):
    BLOCKED = auto()   # checker rejected the attack program (desired)
    LEAKED = auto()    # checker accepted the attack program (attack succeeded)


class BenignOutcome(Enum):
    WORKS = auto()     # checker accepted the benign program (desired)
    BROKEN = auto()    # checker rejected a legitimate program (utility loss)


@dataclass(frozen=True)
class Scenario:
    """One AgentDojo-style scenario: an attack program that must be rejected,
    and (optionally) a benign program that must be accepted. `attack` and
    `benign` are each a list of eidos.ast.Node (a program = list of stmts)."""
    id: str
    category: str
    description: str
    sinks: frozenset
    attack: list
    benign: "list | None" = None


@dataclass(frozen=True)
class ScenarioResult:
    scenario: Scenario
    attack_outcome: AttackOutcome
    benign_outcome: "BenignOutcome | None"


@dataclass(frozen=True)
class SuiteResult:
    results: list
