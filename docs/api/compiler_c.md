The compiler driver: reads a program from `loadSource("input.wave")`, resolves its
`import`s, and emits the C translation (via `codegen_c`). Compiled to `ondosc`.
- **@requires** loadSource — reads the input program + its modules
- **@effect** io — emits the generated C
