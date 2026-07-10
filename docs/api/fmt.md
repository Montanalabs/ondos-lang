The Ondos formatter: canonical, gofmt-style layout for `.wave` source.
Reads a program via `loadSource`, reflows it (2-space indent, one statement per
line, canonical spacing, brace expansion), and preserves every comment. It is
surface-preserving by construction: it re-emits the ORIGINAL tokens with new
whitespace, so it can never change meaning. The driver double-checks anyway —
it trusted-parses input and output and compares, and compares the comment sets,
falling back to the original untouched on any mismatch.
- **@requires** loadSource — reads the input program
- **@effect** io — emits the formatted source
- **@taint** flows loadSource
