# examples/eidos_ast

The self-hosted Eidos front-end: lexer, parser, and AST. Defines the `Node`
ADT (every syntactic form) and a recursive-descent parser threading token
positions functionally. Imported by the checker and the code generators.
- **@pure**

### `fn lex(s)`

Tokenize source text into a list of `{kind, value}` tokens.
- **@param** s — the source string
- **@returns** — the token list (kinds: IDENT, INT, STR, PUNCT)
- **@pure**
- **@taint** flows s

### `type Node =`

The abstract syntax tree: one variant per syntactic form (statements, expressions,
the trust blocks, grants, and declarations). Produced by `parse_program`, consumed
by the checker and the code generators.

### `type PR = PR(nd, ps)`

A parse result: a produced node `nd` and the next token position `ps`. Every
parser function returns one, threading the position functionally.

### `fn parse_program(toks)`

Parse a token list into the program AST (a `Prog(statements)` node).
- **@param** toks — the tokens from `lex`
- **@returns** — a `Prog` `Node`
- **@pure**
- **@taint** flows toks

### `fn render(nd)`

Render an AST `Node` back to a readable string (for debugging / round-trips).
- **@param** nd — a `Node`
- **@returns** — its textual form
- **@pure**
