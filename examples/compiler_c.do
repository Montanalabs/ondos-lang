#! The compiler driver: reads a program from `loadSource("input.do")`, resolves its
#! `import`s, and emits the C translation (via `codegen_c`). Compiled to `eidosc`.
#! @requires loadSource — reads the input program + its modules
#! @effect io — emits the generated C

# compiler_c.do — the native-backend driver: reads a program as trusted source
# and emits its C translation (against native-codegen/runtime/eidos_rt.h). Compiled
# to a native binary (`eidosc`), it turns any Eidos program into standalone C:
#
#   EIDOS_INPUT=app.do EIDOS_RAW_EMIT=1 eidosc > app.c
#   cc -pthread -I native-codegen/runtime app.c -o app && ./app
import codegen_c

grant loadSource trusted
grant emit

let src = loadSource("input.do")
let c = compile_c(src)
privileged { emit(c) }
