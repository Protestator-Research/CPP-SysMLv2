# cpp-sysmlv2

Safe Rust API for checking and parsing SysML v2 / KerML text with the native `sysmlv2check`
library of the [CPP-SysMLv2](https://github.com/Protestator-Research/CPP-SysMLv2) project. It is a
port of the Python package `sysmlv2` (`python/src/sysmlv2`). The crate is imported as `sysmlv2`.

## The native library

The crate does not build the native library; it links a prebuilt shared library
(`libsysmlv2check_native.so`, `libsysmlv2check_native.dylib`, or `sysmlv2check_native.dll` with
`sysmlv2check_native.lib`). Set `SYSMLV2_LIB_DIR` to the directory containing it when building:

```sh
SYSMLV2_LIB_DIR=/path/to/dir cargo test
```

Alternatively, in a git checkout of CPP-SysMLv2 the feature `vendored` builds the library with CMake
(needs the Conan toolchain in `CMAKE_TOOLCHAIN_FILE`; see [../README.md](../README.md)):

```sh
cargo test --features vendored
```

Integration tests and examples find the library through an rpath (Linux, macOS; see [../README.md](../README.md), Runtime). Your own binaries must be
able to find it at run time (rpath, `LD_LIBRARY_PATH`, or next to the executable on Windows).

## Usage

```rust
let result = sysmlv2::check("package P { part def A; part a : A; }")?;
if !result.ok() {
    for diagnostic in result.errors() {
        eprintln!("{diagnostic}");
    }
}

// Options, and the parsed model:
let result = sysmlv2::CheckRequest::new("package P { part def A; }")
    .required_element("PartDefinition", "A")
    .model(true)
    .run()?;
let model = result.model.expect("requested");
println!("{:?}", model.find("P::A"));
```

A request that the checker rejects as a whole (text too large, timeout, ...) is not an `Err`: it
is `Ok(result)` with `result.error` set and `result.ok() == false`. `Err` means the call itself
failed (invalid input, no response, invalid response, unsupported protocol version, rejected
configuration).

`cargo run --example check -- file.sysml` checks a file.

## Things to know

- **One process-wide context.** The native library has a single context and serializes all calls.
  The API therefore consists of free functions. `sysmlv2::configure(&Limits)` changes the limits
  for the whole process (all threads); concurrent checks run one after the other.
- **Slow first request.** The first request that needs a standard library package parses it and
  takes seconds. Call `sysmlv2::preload(["Parts"])` at start-up. `preload(["*"])` loads everything
  and needs a lot of time and memory.
- **No timeout.** A running check cannot be interrupted, and hostile input can take very long.
  Set limits with `configure` when processing untrusted text. An isolated worker process with a
  timeout is not available yet.

## Licence

GPL-3.0-only, like the rest of the project; it applies to programs that link this crate.
