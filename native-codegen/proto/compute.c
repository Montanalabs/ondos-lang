/* Hand-translation of examples/compute.wave — Phase-0 proof that an Ondos program
 * compiles to a standalone native executable (no Rust VM, no Python) with a trace
 * byte-identical to `ondos run`. The Ondos->C generator will emit exactly this.
 *
 *   grant emit
 *   let a = 21
 *   privileged { emit(a + a) }
 */
#include "ondos_rt.h"

int main(void) {
    ei_trace_start();
    Value a = ei_int(21);
    { Value _args[] = { ei_add(a, a) };      /* privileged { emit(a + a) } */
      ei_effect("emit", 1, _args); }
    ei_trace_end();
    return 0;
}
