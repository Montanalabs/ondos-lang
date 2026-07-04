# Release checklist — `eidos` preview

Every box must be green before tagging. Commands assume repo root.

## 1. Correctness

- [ ] Python reference suite green: `python -m pytest -q`
- [ ] Native build clean: `(cd native-vm && cargo build --release)`
- [ ] Native tests green: `(cd native-vm && cargo test --release)`
- [ ] Flagship agents: `eidos check examples/agent_safe.do` → `SAFE` (exit 0);
      `eidos check examples/agent_unsafe.do` → `UNSAFE` (exit 1)

## 2. Self-hosting + reproducible bootstrap

- [ ] Fixpoint: `eidos compile examples/compiler.do` then
      `eidos run-bytecode --input examples/compiler.do --emit <that>` are identical
- [ ] Embedded bootstrap reproducible: `./scripts/verify-bootstrap.sh` passes
- [ ] `eidos bootstrap --verify` passes (in-process re-derivation)

## 3. Safety differential

- [ ] Self-hosted `check` verdict matches the Python oracle over the corpus
- [ ] Red-team battery: no `SAFE` on any laundering program
- [ ] Differential fuzzer: 0 disagreements

## 4. Robustness (panic-free + limits)

- [ ] `cargo fuzz run vm_bytecode` — no new crashes (≥ a few minutes)
- [ ] `cargo fuzz run check_source` — no new crashes (≥ a few minutes)
- [ ] Adversarial CLI fuzz: every exit code in {0,1,2,3}, never 101/signal
- [ ] `--max-steps`, `--timeout`, and the call-depth guard each stop cleanly (exit 3)

## 5. Packaging + metadata

- [ ] `eidos --version` prints the tag version
- [ ] `Cargo.toml` metadata complete (license, repository, keywords, categories)
- [ ] `LICENSE`, `SECURITY.md`, `docs/threat-model.md` present
- [ ] README labeled **preview / not externally audited**

## 6. Cross-platform (CI)

- [ ] `release.yml` matrix green: linux x64/arm64, macos x64/arm64, windows x64
- [ ] Each artifact carries a `.sha256`; aggregated `SHA256SUMS` attached
- [ ] Smoke test in the workflow passed on every platform

## 7. Tag

- [ ] Version bumped in `native-vm/Cargo.toml`
- [ ] Tag `v0.1.0-preview` pushed → `release.yml` builds and drafts the release
- [ ] Release notes state preview status and link the threat model
