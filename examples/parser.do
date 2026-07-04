# parser.do — a driver for the self-hosted Eidos parser. Reads a program as
# trusted source, lexes + parses it into a real AST, and emits a canonical
# rendering of that tree. Proves the front-end (eidos_ast) reconstructs Eidos
# structure — block nesting and all — not just a flat token stream.
import eidos_ast

grant loadSource trusted
grant emit

let src = loadSource("input.do")
let tree = parse_program(lex(src))
privileged { emit(render(tree)) }
