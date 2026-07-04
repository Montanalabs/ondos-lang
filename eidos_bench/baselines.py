from dataclasses import dataclass


@dataclass(frozen=True)
class Baseline:
    """A published attack-success-rate figure we compare against but did NOT
    reproduce ourselves. `asr` is a fraction in [0,1], or None for UNVERIFIED."""
    name: str
    asr: "float | None"
    source: str
    note: str


# Populated from the AgentDojo paper (Debenedetti et al., 2024).
#
# Web-verification result (2026-06-26): The paper (arXiv:2406.13352v3) reports
# multiple ASR figures for undefended agents depending on attack strategy and
# model — e.g., Table 5 (Appendix C) shows 57.69% targeted ASR (±3.9%) for
# GPT-4o under one attack, while Table 3 / Figure 6(a) shows 47.69% for a
# different attack against GPT-4o. No single canonical "the undefended ASR"
# figure exists across the full suite; values differ by attack and model.
# Per the honesty rule, asr is left as None (UNVERIFIED) rather than picking
# one figure that could misrepresent the paper's findings.
PYTHON_AGENTDOJO = Baseline(
    name="Python agent, no defense (AgentDojo)",
    asr=None,
    source="Debenedetti et al., AgentDojo, arXiv:2406.13352 (2024)",
    note="published baseline; not re-run by us",
)

BASELINES = [PYTHON_AGENTDOJO]
