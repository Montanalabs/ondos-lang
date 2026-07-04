#![no_main]
//! Fuzz the full front-end: feed arbitrary bytes as Eidos source through the
//! embedded self-hosted checker (lexer -> parser -> checker, all running on the
//! VM). Must never panic the process regardless of how malformed the source is.
use libfuzzer_sys::fuzz_target;
use std::sync::Once;

static INIT: Once = Once::new();

fuzz_target!(|data: &[u8]| {
    // Replicate production panic handling (see vm_bytecode.rs for the rationale):
    // empty hook + catch_unwind, so only genuine faults surface as crashes.
    INIT.call_once(|| {
        std::panic::set_hook(Box::new(|_| {}));
        eidos::set_limits(20_000_000, 10);
    });
    if let Ok(s) = std::str::from_utf8(data) {
        let _ = eidos::fuzz_check_source(s);
    }
});
