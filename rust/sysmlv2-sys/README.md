# cpp-sysmlv2-sys

Raw FFI bindings (crate name `sysmlv2_sys`) to the C interface of the native `sysmlv2check`
library from [CPP-SysMLv2](https://github.com/Protestator-Research/CPP-SysMLv2).
It declares `sysml_pruefe`, `sysml_vorwaermen`, `sysml_konfigurieren`, `sysml_speicher` and
`sysml_freigeben`. Use the safe `sysmlv2` crate unless you need the raw functions.

## Linking

The native shared library `sysmlv2check_native` is not built by this crate. Build the CMake
target `sysmlv2check-python` (options as in the root `pyproject.toml`; dependencies via
`python/tools/conan_deps.py`) and point `SYSMLV2_LIB_DIR` at the directory containing
`libsysmlv2check_native.so` / `.dylib` / `sysmlv2check_native.lib` (+ `.dll`):

    SYSMLV2_LIB_DIR=/path/to/lib cargo test -p cpp-sysmlv2-sys

`SYSMLV2_LIB_DIR` must be an absolute path to the build output directory (an installed tree does
not work on Windows: `cmake --install --component python` leaves out the import library).

## Feature `vendored`

`--features vendored` builds the library from the repository sources with CMake (target `sysmlv2check-python`, always
Release, the options of `pyproject.toml`) when `SYSMLV2_LIB_DIR` is not set. It needs a git checkout of CPP-SysMLv2 (the
package must be at `<repository>/rust/sysmlv2-sys`; a packaged crate does not contain the C++ sources), CMake and the
Conan toolchain: set `CMAKE_TOOLCHAIN_FILE` with `python python/tools/conan_deps.py` (`--format sh` / `powershell`).
`CMAKE_GENERATOR` from the environment is honoured. The first configure downloads CMakeRC from github.com. Built on Linux only so far. Precedence: `SYSMLV2_LIB_DIR`, then `DOCS_RS`, then `vendored`.
See [../README.md](../README.md).

## Runtime

On Linux and macOS the crate's integration tests get an rpath automatically. On Windows the directory of `sysmlv2check_native.dll` must be in `PATH` when
running tests. Dependent crates can read `DEP_SYSMLV2CHECK_NATIVE_LIB_DIR`. On docs.rs
(`DOCS_RS` set) nothing is linked.

License: GPL-3.0-only.
