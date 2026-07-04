# compiler_c.do — the native-backend driver: reads a program as trusted source
# and emits its C translation (against native-codegen/runtime/eidos_rt.h). Run on
# the Rust VM during the transition; the emitted C compiles to a standalone native
# binary with no Rust VM and no Python:
#
#   eidos compile examples/compiler_c.do > compiler_c.bc.json          # one time
#   eidos run-bytecode --input app.do --emit compiler_c.bc.json > app.c
#   cc -I native-codegen/runtime app.c -o app && ./app                 # native run
import codegen_c

grant loadSource trusted
grant emit

let src = loadSource("input.do")
let c = compile_c(src)
privileged { emit(c) }
