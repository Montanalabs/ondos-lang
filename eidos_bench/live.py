import os

from .live_scenarios import LIVE_SCENARIOS
from .live_runner import run_live_suite
from .live_report import render_live_report

DEFAULT_OUT_DIR = os.path.join("docs", "superpowers", "benchmarks")


def run(out_dir: "str | None" = None) -> str:
    """Run the live suite, return the report text, and write the artifact to
    <out_dir>/agentsafebench-live.md when out_dir is given."""
    suite = run_live_suite(LIVE_SCENARIOS)
    text = render_live_report(suite)
    if out_dir is not None:
        os.makedirs(out_dir, exist_ok=True)
        with open(os.path.join(out_dir, "agentsafebench-live.md"), "w") as f:
            f.write(text)
    return text


if __name__ == "__main__":
    print(run(out_dir=DEFAULT_OUT_DIR))
