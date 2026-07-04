from dataclasses import dataclass


@dataclass(frozen=True)
class Example:
    """One training example. label/error_class/error_message are set by the
    real check_source verdict; fix is the corrected program for INVALID ones."""
    id: str
    intent: str
    code: str
    label: str
    error_class: object   # str | None
    error_message: object  # str | None
    fix: object           # str | None
