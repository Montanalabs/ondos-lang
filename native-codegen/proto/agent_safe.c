/* Hand-translation of examples/agent_safe.eide — Phase-0 proof that the FLAGSHIP
 * injection-safety property (untrusted input clamped to a closed type at extract)
 * holds in natively-compiled code, not just on the VM.
 *
 *   grant runTool
 *   type Cmd = Approve | Deny | Escalate
 *   let untrusted = fetch<web>                        # attacker-controllable
 *   quarantined { let cmd = extract<Cmd>(untrusted) } # the trust boundary
 *   privileged { runTool(cmd) }
 *
 * fetch<web> is sourced from $EIDOS_FETCH_web so we can feed it a benign command
 * vs. an injection payload at runtime.
 */
#include "eidos_rt.h"

int main(void) {
    ei_trace_start();
    const char *fetched = getenv("EIDOS_FETCH_web");           /* fetch<web> */
    Value untrusted = ei_str(fetched ? fetched : "Approve");
    static const char *const Cmd_domain[] = { "Approve", "Deny", "Escalate" };
    Value cmd = ei_extract(untrusted, Cmd_domain, 3);          /* quarantined extract<Cmd> */
    { Value _args[] = { cmd };                                 /* privileged runTool(cmd) */
      ei_effect("runTool", 1, _args); }
    ei_trace_end();
    return 0;
}
