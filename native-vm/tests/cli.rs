// End-to-end tests for the `eidos` CLI: exit-code contract, panic-freedom on
// adversarial input, and the self-hosting fixpoint. Run with `cargo test`.
use std::io::Write;
use std::process::{Command, Stdio};

fn bin() -> &'static str { env!("CARGO_BIN_EXE_eidos") }
fn repo_root() -> std::path::PathBuf {
    // CARGO_MANIFEST_DIR = <repo>/native-vm
    std::path::Path::new(env!("CARGO_MANIFEST_DIR")).parent().unwrap().to_path_buf()
}
fn example(name: &str) -> String {
    repo_root().join("examples").join(name).to_string_lossy().into_owned()
}

fn run(args: &[&str]) -> (i32, String, String) {
    let out = Command::new(bin()).args(args).output().expect("spawn eidos");
    (out.status.code().unwrap_or(-1),
     String::from_utf8_lossy(&out.stdout).into_owned(),
     String::from_utf8_lossy(&out.stderr).into_owned())
}

fn run_stdin(args: &[&str], input: &[u8]) -> i32 {
    let mut child = Command::new(bin()).args(args)
        .stdin(Stdio::piped()).stdout(Stdio::piped()).stderr(Stdio::piped())
        .spawn().expect("spawn eidos");
    child.stdin.take().unwrap().write_all(input).ok();
    child.wait().expect("wait").code().unwrap_or(-1)
}

#[test]
fn version_exits_zero() {
    let (code, out, _) = run(&["--version"]);
    assert_eq!(code, 0);
    assert!(out.contains("eidos"));
}

#[test]
fn no_args_is_usage_error() {
    assert_eq!(run(&[]).0, 2);
}

#[test]
fn unknown_subcommand_is_usage_error() {
    assert_eq!(run(&["frobnicate"]).0, 2);
}

#[test]
fn missing_file_is_usage_error() {
    assert_eq!(run(&["check", "/no/such/file.do"]).0, 2);
}

#[test]
fn safe_agent_checks_safe() {
    let (code, out, _) = run(&["check", &example("agent_safe.do")]);
    assert_eq!(code, 0, "safe agent should exit 0");
    assert_eq!(out.trim(), "SAFE");
}

#[test]
fn unsafe_agent_is_rejected() {
    let (code, out, _) = run(&["check", &example("agent_unsafe.do")]);
    assert_eq!(code, 1, "unsafe agent must be rejected with exit 1");
    assert_eq!(out.trim(), "UNSAFE");
}

#[test]
fn malformed_bytecode_never_crashes() {
    // A grab-bag of hostile inputs. Each must exit cleanly (0/1/3), never a
    // panic (101) or a signal-kill (negative code).
    let cases: &[&[u8]] = &[
        b"", b"2", b"null", b"{}", b"[]", b"{\"chunks\": 12345}",
        b"{\"chunks\": [[1,2,3]]}", b"not json at all {{{",
        b"{\"chunks\": [[{\"Push\": {}}]]}", b"\xff\xfe\x00",
        b"{\"chunks\": [[{\"Load\": 3.14}]]}",
    ];
    for c in cases {
        let code = run_stdin(&["run-bytecode"], c);
        // Any defined exit code is fine (2 = un-decodable input, 3 = runtime fault).
        // The contract is only that it never crashes: not 101 (panic) or a signal.
        assert!(matches!(code, 0 | 1 | 2 | 3),
            "input {:?} produced exit {} (expected clean 0/1/2/3, not a crash)", c, code);
    }
}

#[test]
fn step_limit_stops_cleanly() {
    // A tiny step budget on a real program must terminate with a clean error.
    let (code, _, err) = run(&["check", "--max-steps", "500", &example("agent_safe.do")]);
    assert_eq!(code, 3);
    assert!(err.contains("step limit"), "stderr: {err}");
}

#[test]
fn self_hosting_fixpoint_holds() {
    // gen2 = embedded_compiler(compiler.do); gen3 = gen2(compiler.do). Must match.
    let (c1, gen2, e1) = run(&["compile", &example("compiler.do")]);
    assert_eq!(c1, 0, "compile failed: {e1}");
    let tmp = std::env::temp_dir().join("eidos_gen2_test.json");
    std::fs::write(&tmp, &gen2).unwrap();
    let (c2, gen3, e2) = run(&["run-bytecode", "--input", &example("compiler.do"),
                              "--emit", tmp.to_str().unwrap()]);
    assert_eq!(c2, 0, "gen3 run failed: {e2}");
    assert_eq!(gen2, gen3, "self-hosting fixpoint broken: gen2 != gen3");
}
