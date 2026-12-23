//! Build script: provides the native library `sysmlv2check_native`.
//!
//! Where the library comes from, in this order of precedence:
//! 1. `SYSMLV2_LIB_DIR`: the directory of a prebuilt library is linked (also when the feature `vendored` is on).
//! 2. `DOCS_RS`: documentation build, nothing is linked.
//! 3. Feature `vendored`: the library is built with CMake from the repository sources (needs the Conan toolchain).
//! 4. Otherwise the build fails with instructions.

use std::env;
use std::path::{Path, PathBuf};

fn main() {
    println!("cargo:rerun-if-changed=build.rs");
    println!("cargo:rerun-if-env-changed=SYSMLV2_LIB_DIR");
    println!("cargo:rerun-if-env-changed=DOCS_RS");

    let target_os = env::var("CARGO_CFG_TARGET_OS").unwrap_or_default();
    let target_env = env::var("CARGO_CFG_TARGET_ENV").unwrap_or_default();
    let candidates = library_candidates(&target_os, &target_env);

    let dir = match env::var_os("SYSMLV2_LIB_DIR") {
        Some(d) if !d.is_empty() => PathBuf::from(d),
        _ if env::var_os("DOCS_RS").is_some() => return, // documentation build: nothing is linked
        _ => build_or_panic(&candidates),
    };

    check_library_dir(&dir, &candidates);

    let dir_str = dir.to_string_lossy();
    println!("cargo:rustc-link-search=native={dir_str}");
    println!("cargo:rustc-link-lib=dylib=sysmlv2check_native");
    // Metadata for dependent crates: DEP_SYSMLV2CHECK_NATIVE_LIB_DIR
    println!("cargo:lib_dir={dir_str}");

    // rpath for this crate's integration tests (tests/*.rs). Cargo has no such directive for unit tests and doc tests, and
    // rejects the ones for examples and benches while the crate has none. Link arguments never reach dependent crates:
    // they set their own rpath from DEP_SYSMLV2CHECK_NATIVE_LIB_DIR.
    if target_os == "linux" || target_os == "macos" {
        println!("cargo:rustc-link-arg-tests=-Wl,-rpath,{dir_str}");
    }
}

/// File names of which one must exist at link time (the import library on Windows; a MinGW build names it differently).
/// The first entry is the expected one.
fn library_candidates(target_os: &str, target_env: &str) -> Vec<&'static str> {
    match (target_os, target_env) {
        ("windows", "gnu") => vec![
            "libsysmlv2check_native.dll.a",
            "sysmlv2check_native.dll.a",
            "sysmlv2check_native.lib",
        ],
        ("windows", _) => vec!["sysmlv2check_native.lib"],
        ("macos", _) => vec!["libsysmlv2check_native.dylib"],
        _ => vec!["libsysmlv2check_native.so"],
    }
}

/// Validates a library directory given by the user (or found in the CMake output).
fn check_library_dir(dir: &Path, candidates: &[&str]) {
    // A relative path would mean something different to this script (package directory), to rustc (workspace root), to the
    // build scripts of dependent crates and to the loader at run time (rpath): only absolute paths are accepted.
    if !dir.is_absolute() {
        panic!("SYSMLV2_LIB_DIR={} must be an absolute path", dir.display());
    }
    if !dir.is_dir() {
        panic!(
            "SYSMLV2_LIB_DIR={} is not an existing directory (expected it to contain {})",
            dir.display(),
            candidates[0]
        );
    }
    if !has_library(dir, candidates) {
        panic!(
            "SYSMLV2_LIB_DIR={} does not contain the expected file {}",
            dir.display(),
            candidates.join(" or ")
        );
    }
}

fn has_library(dir: &Path, candidates: &[&str]) -> bool {
    candidates.iter().any(|name| dir.join(name).is_file())
}

/// Without `SYSMLV2_LIB_DIR`: builds the library (feature `vendored`) or fails with instructions.
#[cfg(feature = "vendored")]
fn build_or_panic(candidates: &[&str]) -> PathBuf {
    vendored::build(candidates)
}

#[cfg(not(feature = "vendored"))]
fn build_or_panic(candidates: &[&str]) -> PathBuf {
    panic!(
        "\n\nSYSMLV2_LIB_DIR is not set.\n\
         cpp-sysmlv2-sys links the native library `sysmlv2check_native` ({expected}), which it does not build by default.\n\
         Build it from the CPP-SysMLv2 repository first:\n\
         \x20 1. Install the dependencies with Conan: python python/tools/conan_deps.py (prints CMAKE_TOOLCHAIN_FILE).\n\
         \x20 2. Configure with the options of the root pyproject.toml (BUILD_PYTHON_MODULE=ON, BUILD_SHARED_LIBS=OFF,\n\
         \x20    BUILD_WITH_CHECK=ON, BUILD_WITH_REST=OFF, BUILD_WITH_SERVICES=OFF, BUILD_WITH_ONLINE=OFF, BUILD_TESTING=OFF,\n\
         \x20    SYSMLV2_WERROR=OFF).\n\
         \x20 3. Build the CMake target `sysmlv2check-python`.\n\
         Then set SYSMLV2_LIB_DIR to the directory containing {expected}.\n\
         Inside a git checkout of CPP-SysMLv2 the feature `vendored` does steps 2 and 3 for you (step 1 stays yours).\n\n",
        expected = candidates[0]
    );
}

/// Builds the library with CMake from the repository sources (feature `vendored`).
#[cfg(feature = "vendored")]
mod vendored {
    use super::has_library;
    use std::env;
    use std::path::{Path, PathBuf};

    /// Directories (relative to the repository root) whose changes must trigger a rebuild.
    const WATCHED: &[&str] = &[
        "CMakeLists.txt",
        "check",
        "filehandling",
        "kerml",
        "sysml",
        "sysmlinterfaces",
        "resources",
    ];

    pub fn build(candidates: &[&str]) -> PathBuf {
        // Everything the cmake crate (and cc below it) reads from the environment for this build.
        for var in [
            "CMAKE_TOOLCHAIN_FILE",
            "CMAKE_GENERATOR",
            "CMAKE_GENERATOR_PLATFORM",
            "CMAKE_GENERATOR_TOOLSET",
            "CMAKE",
            "CFLAGS",
            "CXXFLAGS",
        ] {
            println!("cargo:rerun-if-env-changed={var}");
        }

        let root = repository_root();
        for item in WATCHED {
            let path = root.join(item);
            if path.exists() {
                println!("cargo:rerun-if-changed={}", path.display());
            }
        }
        let toolchain = toolchain_file();

        // The cmake crate honours CMAKE_GENERATOR from the environment. A changed generator is NOT handled: CMake refuses
        // a build directory that was configured with another one (`cargo clean -p cpp-sysmlv2-sys` helps).
        // The profile is forced to Release even for cargo's debug builds: the Conan dependencies are Release builds, and on
        // MSVC a Debug/Release mix of the C++ runtime must be avoided.
        let mut config = cmake::Config::new(&root);
        if env::var("CARGO_CFG_TARGET_ENV").as_deref() == Ok("msvc") {
            configure_msvc(&mut config);
        }
        let dst = config
            .profile("Release")
            .define("CMAKE_TOOLCHAIN_FILE", &toolchain)
            .define("BUILD_PYTHON_MODULE", "ON")
            .define("BUILD_SHARED_LIBS", "OFF")
            .define("BUILD_WITH_CHECK", "ON")
            .define("BUILD_WITH_REST", "OFF")
            .define("BUILD_WITH_SERVICES", "OFF")
            .define("BUILD_WITH_ONLINE", "OFF")
            .define("BUILD_TESTING", "OFF")
            .define("SYSMLV2_WERROR", "OFF")
            .build_target("sysmlv2check-python")
            .build();

        find_library_dir(&dst, candidates)
    }

    /// MSVC specifics. NOT TESTED: this branch has never been built on Windows (prefer SYSMLV2_LIB_DIR there).
    fn configure_msvc(config: &mut cmake::Config) {
        // The cmake crate always defines CMAKE_C_FLAGS / CMAKE_CXX_FLAGS, so CMake never applies its own defaults for
        // MSVC. They are needed: the sources test WIN32, and without /EHsc exceptions do not unwind properly.
        config.cflag("/DWIN32 /D_WINDOWS");
        config.cxxflag("/DWIN32 /D_WINDOWS /GR /EHsc");
        // python/tools/conan_deps.py builds the dependencies with the static C runtime by default (compiler.runtime=static).
        config.static_crt(true);
        // Without this the crate passes `-Thost=x64`, which contradicts the toolset that the Conan toolchain forces
        // as soon as the build directory is configured a second time.
        if let Ok(toolset) = env::var("CMAKE_GENERATOR_TOOLSET") {
            if !toolset.is_empty() {
                config.generator_toolset(toolset);
            }
        }
    }

    /// The repository root: two levels above this package (`<root>/rust/sysmlv2-sys`).
    fn repository_root() -> PathBuf {
        let manifest_dir = PathBuf::from(env::var_os("CARGO_MANIFEST_DIR").expect("CARGO_MANIFEST_DIR is set by cargo"));
        let root = manifest_dir
            .parent()
            .and_then(Path::parent)
            .map(Path::to_path_buf)
            .unwrap_or_else(|| manifest_dir.clone());
        let missing: Vec<String> = ["CMakeLists.txt", "check/python/CMakeLists.txt"]
            .iter()
            .filter(|f| !root.join(f).is_file())
            .map(|f| root.join(f).display().to_string())
            .collect();
        if !missing.is_empty() {
            panic!(
                "\n\nThe feature `vendored` builds the native library from the repository sources, but these files are missing:\n\
                 \x20 {}\n\
                 It only works from a git checkout of CPP-SysMLv2 (this package must be at <repository>/rust/sysmlv2-sys),\n\
                 not from a packaged crate. Otherwise build the library yourself and set SYSMLV2_LIB_DIR.\n\n",
                missing.join("\n  ")
            );
        }
        root
    }

    fn toolchain_file() -> String {
        match env::var("CMAKE_TOOLCHAIN_FILE") {
            Ok(file) if !file.is_empty() => file,
            _ => panic!(
                "\n\nThe feature `vendored` needs the Conan toolchain: CMAKE_TOOLCHAIN_FILE is not set.\n\
                 Install the static dependencies once, from the repository root (Conan 2 and a C++ compiler are required):\n\
                 \x20 conan profile detect --force\n\
                 \x20 python python/tools/conan_deps.py --output-folder <dir>          # prints the variables; options: --arch, --format\n\
                 or let your shell take them over:\n\
                 \x20 eval \"$(python python/tools/conan_deps.py --output-folder <dir> --format sh)\"      # Linux / macOS\n\
                 \x20 python python/tools/conan_deps.py --output-folder C:/b/conan --format powershell | Invoke-Expression   # Windows\n\
                 This sets CMAKE_TOOLCHAIN_FILE (and CMAKE_GENERATOR on Windows). Then run cargo again in the same shell.\n\
                 The build uses the options of the root pyproject.toml ([tool.scikit-build]): BUILD_PYTHON_MODULE=ON,\n\
                 BUILD_SHARED_LIBS=OFF, BUILD_WITH_CHECK=ON, BUILD_WITH_REST=OFF, BUILD_WITH_SERVICES=OFF, BUILD_WITH_ONLINE=OFF,\n\
                 BUILD_TESTING=OFF, SYSMLV2_WERROR=OFF, target `sysmlv2check-python`, Release.\n\
                 The first build compiles the whole C++ project (long, memory hungry) and downloads CMakeRC from github.com.\n\n"
            ),
        }
    }

    /// Finds the directory with the library. The root CMakeLists.txt puts the outputs into `<build>/out`; multi-config
    /// generators (Visual Studio, Xcode) add a configuration subdirectory. Which path `cmake::Config::build` returns
    /// when a build target is set differs between versions of the crate, so the candidates are searched.
    fn find_library_dir(dst: &Path, candidates: &[&str]) -> PathBuf {
        let out_dir = PathBuf::from(env::var_os("OUT_DIR").expect("OUT_DIR is set by cargo"));
        let mut bases: Vec<PathBuf> = Vec::new();
        for base in [dst.to_path_buf(), dst.join("build"), out_dir.join("build"), out_dir.clone()] {
            if !bases.contains(&base) {
                bases.push(base);
            }
        }
        let mut searched: Vec<PathBuf> = Vec::new();
        for base in &bases {
            for sub in ["out", "out/Release", "", "Release"] {
                let dir = if sub.is_empty() { base.clone() } else { base.join(sub) };
                if has_library(&dir, candidates) {
                    return dir;
                }
                searched.push(dir);
            }
        }
        panic!(
            "the CMake build finished but none of {} was found in:\n  {}",
            candidates.join(" / "),
            searched.iter().map(|p| p.display().to_string()).collect::<Vec<_>>().join("\n  ")
        );
    }
}
