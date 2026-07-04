from dataclasses import dataclass


@dataclass(frozen=True)
class Trust:
    """Base class for the trust axis of a value's consequence envelope."""


@dataclass(frozen=True)
class Trusted(Trust):
    """A value safe to pass to a privileged action."""


@dataclass(frozen=True)
class Tainted(Trust):
    """A value derived from an untrusted source (web, tool output, etc.)."""
    source: str


def join(a: Trust, b: Trust) -> Trust:
    """Least-trusted wins: the result is tainted if either operand is."""
    if isinstance(a, Tainted):
        return a
    if isinstance(b, Tainted):
        return b
    return Trusted()
