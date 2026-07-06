# Access broker

A **hybrid** injection-safe identity/authorization service. Privilege is centralized in
`capabilities.eide`; each feature is a self-contained vertical slice with its own closed
type, its own `extract` boundary, and a sink **attenuated** to exactly one capability via
`using` — so a slice can never reach another slice's authority. Even the router extracts
the untrusted route into a closed `Endpoint` before it can drive control flow.

## Routes (one attenuated capability each)

| Route | Closed type | Sink | Axes |
|-------|-------------|------|------|
| `Sessions` | `Action = Revoke(Session) \| Keep` | `using revoke { privileged { revoke(a) } }` | Trust, Capabilities |
| `Secrets` | `SecretReq = Read(Secret) \| Deny` | `using readSecret { privileged { readSecret(r) } }` | Trust, Capabilities, Confidence |
| `Roles` | `RoleGrant = Grant(Role) \| Reject` | `using grantRole { commit { grantRole(g) } }` | Trust, Capabilities, Reversibility |

## Run the demo

```sh
examples/services/access-broker/demo.sh
```

Or serve it over HTTP:

```sh
native-codegen/eidos serve examples/services/access-broker --port 8080
curl -X POST http://127.0.0.1:8080/Roles -d 'Grant(Editor)'
```

The service proves `SAFE`, runs each route, and rejects an injected route (or body) at the
`extract` boundary (HTTP 422). `unsafe.eide` — which imports the centralized capabilities
and grants a role from the untrusted body directly — proves `UNSAFE`: the checker follows
taint across modules, so centralizing capabilities cannot hide the misuse.

## Files

- `capabilities.eide` — every `grant` + the program `budget`, in one auditable place.
- `sessions.eide`, `secrets.eide`, `roles.eide` — the three feature slices (each a full taint → trust → effect story).
- `router.eide` — injection-safe routing (extract the untrusted route into a closed `Endpoint`, then `match`).
- `main.eide` — the entry point.
- `unsafe.eide` — the vulnerable variant (the negative example).
