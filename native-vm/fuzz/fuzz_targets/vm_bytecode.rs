#![no_main]
//! Fuzz the bytecode VM directly: feed arbitrary bytes as a bytecode document.
//! The contract is that `fuzz_run_bytecode` NEVER panics the process — every
//! malformed input, internal fault, or step-limit hit must come back as Err.
use libfuzzer_sys::fuzz_target;
use std::sync::Once;

static INIT: Once = Once::new();

fuzz_target!(|data: &[u8]| {
    INIT.call_once(|| {
        // Replicate PRODUCTION panic handling so the fuzzer tests what ships:
        // the VM installs an empty hook and recovers internal panics via
        // catch_unwind. libfuzzer-sys otherwise installs a hook that aborts on
        // every panic (treating intentional, caught faults as crashes). With the
        // empty hook + panic=unwind, only *genuine* faults libfuzzer/ASan detect
        // (SIGSEGV, stack overflow, heap errors) surface — exactly the contract.
        std::panic::set_hook(Box::new(|_| {}));
        // Tight limits keep each iteration fast and self-terminating.
        eidos::set_limits(2_000_000, 5);
    });
    if let Ok(s) = std::str::from_utf8(data) {
        // A panic escaping here aborts the process and libFuzzer records a crash.
        let _ = eidos::fuzz_run_bytecode(s);
    }
});
