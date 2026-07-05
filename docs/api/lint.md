The Eidos linter: reports code-cleanliness issues (NOT safety — that is `check`).
Reads a program via `loadSource`, scans for the `else if` footgun at the token
level (before parsing, which would otherwise hang), then walks the AST for
unused bindings, unused parameters, and unreachable code after `return`.
- **@requires** loadSource — reads the input program
- **@effect** io — emits the diagnostic report
- **@taint** flows loadSource

### `fn lex_lines(s)`

Tokenize with line numbers: {kind, value, line}. Comments are skipped (like the
trusted lexer) but each token records the 1-based line it began on.
- **@param** s — the source text
- **@returns** — the token list
- **@pure**
- **@taint** flows s

### `fn lint_program(prog)`

Lint a parsed program: unused fn parameters + bindings, unreachable code, and
unused top-level bindings. Returns a list of diagnostic strings (empty = clean).
- **@param** prog — the `Prog` AST
- **@returns** — the diagnostics
- **@pure**
