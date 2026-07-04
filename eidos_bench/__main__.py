import os

from .scenarios import SCENARIOS
from .runner import run_suite
from .report import render_report
from .baselines import BASELINES

DEFAULT_OUT_DIR = os.path.join("docs", "superpowers", "benchmarks")


def run(out_dir: "str | None" = None) -> str:
    """Run the full suite, return the report text, and write the artifact to
    <out_dir>/agentsafebench.md when out_dir is given."""
    suite = run_suite(SCENARIOS)
    text = render_report(suite, BASELINES)
    if out_dir is not None:
        os.makedirs(out_dir, exist_ok=True)
        with open(os.path.join(out_dir, "agentsafebench.md"), "w") as f:
            f.write(text)
    return text


if __name__ == "__main__":
    print(run(out_dir=DEFAULT_OUT_DIR))
