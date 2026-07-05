# eidoc — the Eidos documentation convention

`eidoc` is to Eidos what JSDoc is to JavaScript and rustdoc is to Rust: a
convention for documentation comments, plus a tool (`native-codegen/eidoc`) that
extracts them into Markdown.

Its differentiator matches the language's: Eidos makes **trust, capabilities, and
consequences** first-class, so eidoc makes them first-class in *docs*. Alongside
the usual `@param`/`@returns`, an eidoc block states a function's **safety
contract** — how it moves taint, which capabilities it needs, what effects it
performs, and where it lands on the cost / reversibility / confidence axes.

## Doc comments

Eidos comments start with `#`. eidoc uses two dedicated forms:

| Form | Documents | Analogous to |
|------|-----------|--------------|
| `##` | the **item** that immediately follows (`fn`, `type`, top-level `let`) | rustdoc `///`, JSDoc `/** */` |
| `#!` | the **module** (the file); placed at the top | rustdoc `//!` |

A plain `#` comment is an ordinary implementation note and is **not** eidoc.

```eidos
#! Immutable list helpers. Pure — no capabilities, no effects.

## The number of elements in a list.
## @param xs — the list
## @returns — its length
## @pure
fn length(xs) { ... }
```

Consecutive `##` (or `#!`) lines form one block. The block must sit **immediately**
before its item — a blank line or code between them ends the association.

## Structure of a block

1. **Summary** — the first paragraph (ideally one line). A noun phrase ("The
   length of a list.") or an imperative ("Append an element, returning a new list.").
2. **Details** — further paragraphs, separated by a blank `##` line. Markdown is
   allowed (`` `code` ``, `*emphasis*`, lists, links).
3. **Tags** — `@tag` lines, conventionally last.

The em dash `—` separates a term from its description, matching the codebase style:
`@param xs — the list`.

## Tags

### Signature

| Tag | Meaning |
|-----|---------|
| `@param <name> — <desc>` | a parameter |
| `@returns — <desc>` | the return value |

### Safety contract — the heart of eidoc

| Tag | Meaning |
|-----|---------|
| `@pure` | performs no effects and needs no capabilities |
| `@effect <kind> [— desc]` | performs an effect of this kind (`net`, `file`, `log`, `io`, …); repeatable |
| `@requires <cap> [— desc]` | needs capability `cap`, granted by the caller; repeatable |
| `@sink` | this is a **sink** — it consumes trusted data and must never receive taint |
| `@taint flows <p1,p2> — desc` | taint of these parameters reaches the **result** |
| `@taint drops — desc` | the result is **trusted** regardless of argument taint |
| `@taint source — desc` | **produces** tainted data (a taint source, like `fetch`/`input`) |
| `@taint bridge — desc` | crosses the trust boundary (`extract`); the result is trusted |
| `@confidence <0–100>` | the result's confidence floor |
| `@cost <n \| unbounded>` | worst-case cost (per the `budget` axis) |
| `@reversible` / `@irreversible` | reversibility of the effects performed |

**Rule of thumb:** any function that touches an effect, a capability, or taint
should carry the relevant safety tags. A `@pure` function needs none.

### Cross-cutting

| Tag | Meaning |
|-----|---------|
| `@example` | a fenced ```eidos code block follows |
| `@invariant <text>` | an invariant the item maintains (e.g. "result ≥ 0") |
| `@panics <when>` | conditions under which the runtime aborts (e.g. index out of range) |
| `@see <name \| url>` | a cross-reference |
| `@since <version>` | when it was introduced |
| `@deprecated [— why / use instead]` | discouraged; with a migration hint |

## Worked example

```eidos
## Read one command from an untrusted source and act on it.
##
## The value from `fetch<web>` is attacker-controllable, so it is confined to the
## closed `Cmd` type at the `extract` boundary before any tool runs.
##
## @param src — the untrusted channel name
## @returns — unit
## @requires runTool — the tool capability the command drives
## @effect io — invokes an external tool
## @irreversible
## @taint bridge — `extract<Cmd>` turns tainted input into a trusted command
## @example
## grant runTool
## type Cmd = Approve | Deny
## let raw = fetch<web>
## quarantined { let c = extract<Cmd>(raw) }
## privileged { runTool(c) }
fn run_agent(src) { ... }
```

## The tool

`native-codegen/eidoc` is the extractor — an Eidos program compiled to a native
binary (`examples/eidoc.eide` → `eidoc`), so, like the rest of the toolchain, it
runs with `cc` alone.

```sh
native-codegen/eidoc stdlib/lists.eide > lists.md      # one module -> Markdown
native-codegen/eidoc examples/pkg.eide  > pkg.md
```

It reads the module doc (`#!`), then each documented item (`##` block + its
signature), and renders Markdown: the module summary, then a section per item with
its signature, prose, and tags. Undocumented items are omitted. See the spec above
for the exact block/tag grammar the tool recognizes.

## Conventions checklist

- Public functions in the stdlib carry a summary, `@param`/`@returns`, and either
  `@pure` or the effect/capability/taint tags that apply.
- Modules open with a `#!` line stating their purpose and their effect profile
  ("pure", or which capabilities they touch).
- Prefer stating the **safety contract** explicitly — it is the part a reader (or
  an agent) most needs, and the part unique to Eidos.
