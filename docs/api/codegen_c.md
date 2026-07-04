# examples/codegen_c

The native (C) back-end: walks the eidos_ast AST and emits C against the runtime
shim (native-codegen/runtime/eidos_rt.h), plus module-import resolution.
- **@pure**

### `fn gen_expr(nd, cx)`

Generate the C expression for an AST expression node (literals, operators,
calls, enum/record/list/map construction, field/index access, fetch, extract).
- **@param** nd — an expression `Node`
- **@param** cx — codegen context `{sinks, fns}`
- **@returns** — the C expression string
- **@pure**

### `fn gen_stmt(nd, cx)`

Generate the C statement(s) for an AST statement node: `let`/assignment, effect
and function calls, `return`, `if`/`while`, `match` (lowered to tag dispatch), and
the trust blocks (transparent to codegen; enforced by the checker).
- **@param** nd — a statement `Node`
- **@param** cx — codegen context `{sinks, fns}`
- **@returns** — the C statement string
- **@pure**

### `fn emit_program(ss)`

Emit the full C translation of a resolved statement list: the runtime include,
closed-type domain arrays, function prototypes + definitions, and a `main` that
runs the top-level body on a large-stack thread.
- **@param** ss — the (import-merged) top-level statements
- **@returns** — the C source string
- **@pure**

### `fn compile_c(src)`

Compile Eidos source to a complete C program: resolve `import`s, then emit.
The top-level entry of the C back-end.
- **@param** src — the program source (with its imports resolvable via loadSource)
- **@returns** — the generated C, as a string
- **@pure**
