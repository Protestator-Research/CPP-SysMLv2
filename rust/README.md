# Rust interface

Rust bindings for the SysML v2 / KerML checker and parser of CPP-SysMLv2. They are a port of the Python package
`sysmlv2` (`python/`) and wrap the same native library, `sysmlv2check_native` (CMake target `sysmlv2check-python`).

| Directory | Package | Crate name | Content |
| --- | --- | --- | --- |
| `sysmlv2-sys/` | `cpp-sysmlv2-sys` | `sysmlv2_sys` | Raw FFI declarations and the build script that provides the native library. |
| `sysmlv2/` | `cpp-sysmlv2` | `sysmlv2` | Safe API: `check`, `CheckRequest`, `preload`, `configure`, the parsed model. Use this one. |

```rust
let result = sysmlv2::check("package P { part def A; part a : A; }")?;
println!("ok: {}", result.ok());
```

## Prerequisites

- A Rust toolchain (the workspace declares `rust-version = 1.71`).
- The native library `sysmlv2check_native`: `libsysmlv2check_native.so` (Linux), `libsysmlv2check_native.dylib` (macOS) or
  `sysmlv2check_native.dll` with the import library `sysmlv2check_native.lib` (Windows).
- To build that library: CMake >= 3.21, a C++ compiler, Python 3 and [Conan 2](https://conan.io). The C++ dependencies
  (Boost, ANTLR4 runtime, pugixml, ...) come from Conan as static libraries.

The crates do not contain the native library. There are two ways to get it.

## 1. Prebuilt library: `SYSMLV2_LIB_DIR`

Build the library once from a checkout of this repository, using the options of the root `pyproject.toml`
(`[tool.scikit-build]`). Linux / macOS:

```sh
# from the repository root
conan profile detect --force
eval "$(python python/tools/conan_deps.py --output-folder build/rust/conan --format sh)"   # sets CMAKE_TOOLCHAIN_FILE
cmake -S . -B build/rust/cmake -DCMAKE_BUILD_TYPE=Release \
  -DBUILD_PYTHON_MODULE=ON -DBUILD_SHARED_LIBS=OFF -DBUILD_WITH_CHECK=ON \
  -DBUILD_WITH_REST=OFF -DBUILD_WITH_SERVICES=OFF -DBUILD_WITH_ONLINE=OFF \
  -DBUILD_TESTING=OFF -DSYSMLV2_WERROR=OFF
cmake --build build/rust/cmake --target sysmlv2check-python
```

The library is in `build/rust/cmake/out/`. Point `SYSMLV2_LIB_DIR` at that directory (an **absolute** path):

```sh
cd rust
SYSMLV2_LIB_DIR="$PWD/../build/rust/cmake/out" cargo test --workspace
```

Windows (PowerShell; keep the paths short, Windows limits path length):

```powershell
conan profile detect --force
python python/tools/conan_deps.py --output-folder C:/b/rust/conan --format powershell | Invoke-Expression   # CMAKE_TOOLCHAIN_FILE, CMAKE_GENERATOR, ...
cmake -S . -B C:/b/rust/cmake -DBUILD_PYTHON_MODULE=ON -DBUILD_SHARED_LIBS=OFF -DBUILD_WITH_CHECK=ON `
  -DBUILD_WITH_REST=OFF -DBUILD_WITH_SERVICES=OFF -DBUILD_WITH_ONLINE=OFF -DBUILD_TESTING=OFF -DSYSMLV2_WERROR=OFF
cmake --build C:/b/rust/cmake --config Release --target sysmlv2check-python
$env:SYSMLV2_LIB_DIR = "C:/b/rust/cmake/out/Release"     # Visual Studio generator: out/Release
$env:PATH = "C:\b\rust\cmake\out\Release;$env:PATH"      # Windows has no rpath: the DLL must be found through PATH
cd rust; cargo test --workspace
```

`SYSMLV2_LIB_DIR` must be the build output directory, not an installed tree: `cmake --install --component python`
leaves out the Windows import library.

## 2. Feature `vendored`: cargo builds the library

With `--features vendored` the build script of `cpp-sysmlv2-sys` runs CMake itself (target `sysmlv2check-python`, always
Release, same options as above). It only works inside a git checkout of CPP-SysMLv2 (the C++ sources are two directories
above the crate), and it needs the Conan toolchain in the environment:

```sh
# from the repository root
conan profile detect --force
eval "$(python python/tools/conan_deps.py --output-folder build/rust/conan --format sh)"   # sets CMAKE_TOOLCHAIN_FILE
cd rust
cargo test --workspace --features cpp-sysmlv2/vendored -j2
```

On Windows run the `conan_deps.py ... --format powershell | Invoke-Expression` line of section 1 first (it also sets
`CMAKE_GENERATOR`). The first build compiles the whole C++ project; it takes a long time and a lot of memory. The library ends up
in the `OUT_DIR` of the build script of `cpp-sysmlv2-sys` inside cargo's target directory (`.../build/out`). If `SYSMLV2_LIB_DIR` is set, it wins
and nothing is built. Without the toolchain the build stops with a message explaining the steps.

Notes:

- The first CMake configure downloads CMakeRC from github.com (`resources/CMakeLists.txt`, FetchContent): it needs network access.
- `-j2` also limits the C++ build (the job count of cargo is passed on). A debug and a `--release` build of cargo each compile
  the C++ project once (separate `OUT_DIR`s).
- After changing `CMAKE_GENERATOR`, run `cargo clean -p cpp-sysmlv2-sys`: CMake refuses a build directory of another generator.
- Windows: this path has never been built there (see Platforms); prefer `SYSMLV2_LIB_DIR`. If you try it, use a short target
  directory (`CARGO_TARGET_DIR=C:\t`), the generated resource files have long paths.

## Running the tests

```sh
cd rust
SYSMLV2_LIB_DIR=/absolute/path/to/dir cargo test --workspace
cargo clippy --workspace --all-targets -- -D warnings
cargo doc --workspace --no-deps
```

The first check parses the standard library and takes seconds; the tests share one process-wide context.

## Using the crate from another project

There is no registry release. Use a git dependency (the packages are in the `rust/` subdirectory; cargo finds them by name):

```toml
[dependencies]
cpp-sysmlv2 = { git = "https://github.com/Protestator-Research/CPP-SysMLv2" }
# optionally pin: branch = "...", tag = "...", or rev = "..."
```

and build with `SYSMLV2_LIB_DIR` set to a directory with the native library. `features = ["vendored"]` also works with a git
dependency (cargo checks out the whole repository), together with the Conan toolchain described above.

## Runtime

The native library is a shared library and must be found by the loader when your program starts:

- Linux / macOS: the integration tests (`tests/`) and examples of this workspace get an rpath automatically. Unit-test and
  doc-test binaries do not; on macOS they still load the library, so run `cargo test` there with
  `DYLD_FALLBACK_LIBRARY_PATH="$SYSMLV2_LIB_DIR"`. For your own binaries set an rpath (for example `RUSTFLAGS="-C link-arg=-Wl,-rpath,$SYSMLV2_LIB_DIR"`), `LD_LIBRARY_PATH` /
  `DYLD_LIBRARY_PATH`, or install the library into a standard location.
- Windows: put `sysmlv2check_native.dll` next to the executable or its directory into `PATH`.

Dependent crates can read the library directory from `DEP_SYSMLV2CHECK_NATIVE_LIB_DIR` in their build script.

## Platforms

Developed and tested on Linux x86_64. The build script and the workflow `.github/workflows/rust.yml` also cover Windows x86_64
and macOS arm64; that code has not been run yet on those platforms.

## Licence

GPL-3.0-only, like the rest of the project. The licence applies to programs that link these crates.
