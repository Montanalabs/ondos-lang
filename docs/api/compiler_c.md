# examples/compiler_c

The compiler driver: reads a program from `loadSource("input.do")`, resolves its
`import`s, and emits the C translation (via `codegen_c`). Compiled to `eidosc`.
- **@requires** loadSource — reads the input program + its modules
- **@effect** io — emits the generated C
