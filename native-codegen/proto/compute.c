/* Hand-translation of examples/compute.eide — Phase-0 proof that an Eidos program
 * compiles to a standalone native executable (no Rust VM, no Python) with a trace
 * byte-identical to `eidos run`. The Eidos->C generator will emit exactly this.
 *
 *   grant emit
 *   let a = 21
 *   privileged { emit(a + a) }
 */
#include "eidos_rt.h"

int main(void) {
    ei_trace_start();
    Value a = ei_int(21);
    { Value _args[] = { ei_add(a, a) };      /* privileged { emit(a + a) } */
      ei_effect("emit", 1, _args); }
    ei_trace_end();
    return 0;
}
