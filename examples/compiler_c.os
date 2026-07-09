#! The compiler driver: reads a program from `loadSource("input.os")`, resolves its
#! `import`s, and emits the C translation (via `codegen_c`). Compiled to `ondosc`.
#! @requires loadSource — reads the input program + its modules
#! @effect io — emits the generated C

# compiler_c.os — the native-backend driver: reads a program as trusted source
# and emits its C translation (against native-codegen/runtime/ondos_rt.h). Compiled
# to a native binary (`ondosc`), it turns any Ondos program into standalone C:
#
#   ONDOS_INPUT=app.os ONDOS_RAW_EMIT=1 ondosc > app.c
#   cc -pthread -I native-codegen/runtime app.c -o app && ./app
import codegen_c

grant loadSource trusted
grant emit

let src = loadSource("input.os")
let c = compile_c(src)
privileged { emit(c) }
