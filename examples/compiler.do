# compiler.do — the self-hosted Eidos compiler, driver. Reads a program as
# trusted source, and emits its BYTECODE as JSON (the document eidos-vm runs).
# Written entirely in Eidos: with this compiled once (by the Python toolchain,
# for now) and run on the native VM, the toolchain compiles Eidos → bytecode
# with no Python in the loop:
#
#   eidos emit-bytecode compiler.do > compiler.bc.json      # one-time bootstrap
#   echo '<program>' | eidos-vm compiler.bc.json            # -> program bytecode
#   eidos-vm program.bc.json                                # -> run the program
import codegen

grant loadSource trusted
grant emit

let src = loadSource("input.do")
let bytecode = compile_resolved(src)   # resolves the program's `import`s (via loadSource)
privileged { emit(bytecode) }
