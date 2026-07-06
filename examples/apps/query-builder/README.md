# Query builder

Untrusted input is a set of filters; they can only become a `Where` clause over a closed set of `Field`s, never raw SQL. Injection is structurally impossible — a filter that is not a declared `Field` cannot be represented, so it is rejected at the boundary.

- **Untrusted input:** `fetch<web>` — a filter string
- **Closed type:** `type Field = Status | Owner | Created | Priority`, then `type Clause = Where(Field) | All`
- **Sink / capability:** `grant query` → `query(c)`
- **Consequence axes:** Trust

## Run the demo

```sh
examples/apps/query-builder/demo.sh
```

The safe agent proves `SAFE`, runs on a benign input, and **rejects an injection
payload at the trust boundary (exit 3)**. The vulnerable version proves `UNSAFE` — it
never compiles to a runnable agent.

## Files

- `query-builder_safe.eide` — the correct design.
- `query-builder_unsafe.eide` — the tempting-but-wrong version (the negative example a model must learn to reject).
- `eidos.toml` — the project manifest (each app is a self-contained Eidos project).
