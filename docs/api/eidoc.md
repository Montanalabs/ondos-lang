# examples/eidoc

eidoc — the Eidos documentation generator. Extracts eidoc comments from a
source file and emits Markdown: `#!` lines document the module; a run of `##`
lines documents the `fn`/`type` that immediately follows. See docs/eidoc.md.
Compiled to a native binary via eidosc.

- **@requires** loadSource — reads the input module (via $EIDOS_INPUT)
- **@effect** io — emits the Markdown to stdout

### `fn has_prefix(line, p)`

Does the trimmed line begin with prefix `p`?
- **@param** line — a source line
- **@param** p — the prefix to test
- **@returns** — true if `line`, trimmed, starts with `p`
- **@pure**

### `fn strip_marker(line)`

Strip a leading `##`/`#!` marker (and one optional space) from a doc line.
- **@param** line — a `##` or `#!` line
- **@returns** — the doc text after the marker
- **@pure**

### `fn sig_of(t)`

The signature of a `fn`/`type` line, without its trailing body brace.
- **@param** t — a trimmed `fn ...`/`type ...` line
- **@returns** — the signature text
- **@pure**

### `fn is_item(t)`

Is a trimmed line the start of a documentable item (`fn`/`type`)?
- **@pure**

### `fn render_line(line)`

Render one doc line to Markdown: a `@tag …` line becomes a bold bullet.
- **@param** line — a stripped doc line
- **@returns** — a Markdown line (newline-terminated)
- **@pure**

### `fn render_doc(lines, i, acc)`

Render a list of stripped doc lines to Markdown.
- **@param** lines — the doc block
- **@returns** — the rendered Markdown
- **@pure**

### `type St = St(pending, modlines, out)`

Extraction state: the pending doc block, the module-doc lines, and the output.

### `fn walk(lines, i, st)`

Walk the source lines, associating each `##` block with the next `fn`/`type`.
- **@param** lines — the source split into lines
- **@param** st — the running extraction state
- **@returns** — the final state
- **@pure**
