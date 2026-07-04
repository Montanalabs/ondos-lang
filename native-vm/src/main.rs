// Thin binary entry point. All logic lives in the `eidos` library crate (lib.rs)
// so it can be exercised by integration tests and the cargo-fuzz targets.
fn main() {
    std::process::exit(eidos::run());
}
