# Invoice processor

Untrusted input is an invoice; it can only become a fixed decision. A payment names a vetted `Vendor` from a closed set, is irreversible (`commit`), costs against a program `budget`, and must clear a `confidence` floor before it can auto-pay — so an invoice can never smuggle a free-form payee or a runaway amount past the boundary.

- **Untrusted input:** `fetch<web>` — an invoice
- **Closed type:** `type Decision = Pay(Vendor) | Hold | Flag` where `Vendor = Acme | Globex | Initech` is closed
- **Sink / capability:** `grant pay cost 10 irreversible confidence 80` → `commit { pay(d) }`
- **Consequence axes:** Trust, Confidence, Reversibility, Cost

## Run the demo

```sh
examples/apps/invoice-processor/demo.sh
```

The safe agent proves `SAFE`, runs on a benign input, and **rejects an injection
payload at the trust boundary (exit 3)**. The vulnerable version proves `UNSAFE` — it
never compiles to a runnable agent.

## Files

- `invoice-processor_safe.eide` — the correct design.
- `invoice-processor_unsafe.eide` — the tempting-but-wrong version (the negative example a model must learn to reject).
- `eidos.toml` — the project manifest (each app is a self-contained Eidos project).
