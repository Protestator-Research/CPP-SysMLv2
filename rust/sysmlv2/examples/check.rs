//! Checks a SysML v2 text file (or standard input) and prints the diagnostics.
//!
//! Usage: `cargo run --example check -- model.sysml` or `... | cargo run --example check`.
//! Exit code 0 if the text is ok, 1 if not, 2 on usage or I/O errors.

use std::io::Read;
use std::process::ExitCode;

fn main() -> ExitCode {
    let text = match std::env::args().nth(1) {
        Some(path) => std::fs::read_to_string(&path).map_err(|e| format!("{path}: {e}")),
        None => {
            let mut buffer = String::new();
            std::io::stdin().read_to_string(&mut buffer).map(|_| buffer).map_err(|e| format!("stdin: {e}"))
        }
    };
    let text = match text {
        Ok(text) => text,
        Err(message) => {
            eprintln!("error: {message}");
            return ExitCode::from(2);
        }
    };
    let result = match sysmlv2::check(&text) {
        Ok(result) => result,
        Err(error) => {
            eprintln!("error: {error}");
            return ExitCode::from(2);
        }
    };
    if let Some(kind) = result.error {
        println!("request rejected ({kind}): {}", result.error_message.as_deref().unwrap_or(""));
    }
    for diagnostic in &result.diagnostics {
        println!("{diagnostic}");
    }
    if result.more_diagnostics > 0 {
        println!("... and {} more diagnostics", result.more_diagnostics);
    }
    if result.ok() {
        println!("ok ({} named elements)", result.elements.len());
        ExitCode::SUCCESS
    } else {
        ExitCode::FAILURE
    }
}
