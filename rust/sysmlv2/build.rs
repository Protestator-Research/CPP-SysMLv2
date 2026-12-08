//! Build script: lets integration tests and examples find the native shared library without
//! `LD_LIBRARY_PATH` by adding the library directory (published by `cpp-sysmlv2-sys`) as rpath.

//!
//! Cargo has no such directive for the unit tests of the library and for doc tests: everything that calls the native
//! library is tested in `tests/`, and doc examples that call it are `no_run`.

use std::env;

fn main() {
    println!("cargo:rerun-if-changed=build.rs");

    // Absent for documentation builds (DOCS_RS), where nothing is linked.
    let dir = match env::var("DEP_SYSMLV2CHECK_NATIVE_LIB_DIR") {
        Ok(dir) if !dir.is_empty() => dir,
        _ => return,
    };
    let target_os = env::var("CARGO_CFG_TARGET_OS").unwrap_or_default();
    if target_os == "linux" || target_os == "macos" {
        println!("cargo:rustc-link-arg-tests=-Wl,-rpath,{dir}");
        println!("cargo:rustc-link-arg-examples=-Wl,-rpath,{dir}");
    }
}
