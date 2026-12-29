# C++ SysML v2 Implementation
This library gives an implementation of the SysML v2 standard and KerML standard. This allows developers to implment own applications with this library. The existence of this library is the proof, that SysML v2 can be implemented in C++.

## Table of Contents

[toc]

## Build Status
The System and Tests: [![C/C++ CI](https://github.com/Protestator-Research/CPP-SysMLv2/actions/workflows/mainbuild.yml/badge.svg)](https://github.com/Protestator-Research/CPP-SysMLv2/actions/workflows/mainbuild.yml)

## Licensing 

This software is licensed under the GPL v3, allowing a free and open source editing of the code. We want to offer you the option to use this libary also for commercial project. This will be done in a later step, since we are currently developing this from the ground up.



## Building and usage

We offer the build work flow with conan and standalone.

### Conan Build

One of the Todos we have is to offer this library in the conan central repositories. But this can be done, if the implementation is done. You will be informed.

With this build the conan file is provided, allowing you to install the dependencies and then to build the files.

```bash
mkdir build && cd build
conan install ..
conan build ..
```



### Standalone Build

Please install the dependencies required for the build:

#### Dependencies

| Dependency        | Minimum Version |
| ----------------- |-----------------|
| antlr4-cppruntime | 4.13.1          |
| boost             | Min 1.83.0      |
| nlohmann_json     | Min 3.11.2      |
| date              | 3.0.1           |
| gtest             | 1.14.0          |

We are working on an option to only use a part of the dependencies. This will be depended on the modules that are used.

#### Build

For the build we require you to have CMake installed. This allows to have one implementation for all operating systems.

To generate the build files for your system use the following command.

```bash
mkdir build && cd build
cmake ..
make
```

For the install option use the following command install.

```bash
make install 
```

#### Build options

| CMake option                            | Conan option    | Default | Meaning |
| --------------------------------------- | --------------- | ------- | ------- |
| `BUILD_WITH_REST`                       | `with_rest`     | ON      | the SysML v2 REST entities |
| `BUILD_WITH_SERVICES`                   | `with_services` | ON      | the services (`InstanceManager`, ...) |
| `BUILD_WITH_PARSING`                    | `with_parsing`  | ON      | the KerML / SysML v2 parser, `Workspace`, the embedded standard library |
| `BUILD_WITH_ONLINE`                     | `with_online`   | ON      | the online part of the services (`SysMLAPIImplementation`, the client of a SysML v2 API server) |
| `BUILD_WITH_CHECK`                      | `with_check`    | OFF     | `sysmlv2check`, the checker for SysML v2 texts (see below) |
| `SYSMLV2_WERROR`                        | -               | ON      | compiler warnings are errors (switch off for Emscripten or optimized builds with new compilers) |

##### BUILD_WITH_ONLINE

The online part of `sysmlv2service` (`services/*/online/*`, `SysMLAPIImplementation`) talks to a SysML v2 API server and is the only part of the
library that needs libcurl. With `BUILD_WITH_ONLINE=OFF` (`conan install .. -o with_online=False`) these files are neither built nor linked, the
libcurl requirement is dropped from the Conan recipe (`date`, which is only used by the REST entities through `date/date.h`, is switched to its header-only
variant, because its time zone library needs libcurl, too), and the remaining services such as `InstanceManager` work as before. The default is ON, so nothing changes for existing users.

With `BUILD_WITH_ONLINE=ON` the library also needs **OpenSSL** (Conan: `openssl/[>=3 <4]`, the same range as `libcurl`, so a consumer may pin an exact
version such as `openssl/3.6.5`; CMake: `find_package(OpenSSL)`, the targets `OpenSSL::SSL` and `OpenSSL::Crypto`). The recipe sets `libcurl/*:with_ssl=openssl`,
because libcurl has to use the same TLS library. `openssl` is `shared` together with the
other packages (`-o "&:shared=False"` makes it static). OpenSSL is private to the library: no OpenSSL type or header is part of the installed headers. Builds with
`with_online=False` (Python, Rust, WebAssembly) do not need OpenSSL.

The online part contains the handling of servers with a certificate that is not officially valid (self-signed, unknown issuer, expired, wrong host name):

* `checkServerCertificate(serverAddress, acceptedSha256, caFile, isCancelled)` (`ServerCertificate.h`) does only a TLS handshake (`CURLOPT_CONNECT_ONLY`), so no
  HTTP request and no credentials are sent. It answers `Trusted` (normal verification succeeded, also for `http://` addresses, which are not contacted),
  `Accepted` (not valid, but the fingerprint is the accepted one) or `Untrusted` (`Changed` if an accepted fingerprint was given and the certificate is another one),
  together with the data of the certificate (`CertificateInfo`: SHA-256 fingerprint, subject, issuer, validity, DNS and IP alternative names, reason).
* The trust is the **SHA-256 over the DER encoding of the whole leaf certificate**, written as 32 upper-case hex pairs separated by colons (`AB:CD:...`).
  `normalizeCertificateFingerprint` accepts upper and lower case, colons and white space. A fingerprint that is not exactly 64 hex digits matches nothing (fail closed).
  A new certificate for the same key has another fingerprint and has to be accepted again.
* `performHttpRequest(HttpRequestParameters)` (`HttpRequest.h`) performs one request (GET without, POST/PUT with a body, a cancel callback) and returns status, body and raw
  headers also for a status outside of 2xx. With `AcceptedCertificateSha256` only a server with exactly this certificate is accepted (the chain verification is replaced by the
  fingerprint comparison, the host name is not checked in this mode only); without it the behaviour is the normal verification, exactly as before.
  `SysMLAPIImplementation::setAcceptedCertificate` does the same for all its requests.
* A certificate that is not accepted throws `EXCEPTIONS::CertificateError` (derived from `ConnectionError`, `errorType()` is `PEER_FAILED_VERIFICATION`) during the
  handshake, before anything of the HTTP request (token, password) is sent.
* One handshake only: `checkServerCertificate` makes a single handshake with the normal verification and reads the certificate that this handshake judged
  (no second handshake, so the reported certificate is the one that was rejected). The scheme is judged as libcurl does (`https:/host` is https, an address without
  scheme is http and returns `Trusted` without a connection); a malformed address throws `ConnectionError` `URL_FORMAT`.
* Proxies: a plain `http://` proxy (CONNECT tunnel) works in all modes. An HTTPS proxy works for ordinary verified requests, but libcurl runs the same TLS callbacks for it, so
  its certificate must never be taken for the one of the server: `checkServerCertificate` and requests with an accepted certificate throw a `ConnectionError` of type `PROXY`
  (never a `CertificateError`) if the HTTPS proxy is involved in a failure; an accepted certificate cannot be used through an HTTPS proxy.
* Requests are limited to the protocols `http` and `https`; with an accepted certificate only to `https` (an `http://` URL fails before anything is sent).
* libcurl must use the same OpenSSL as the library (`conanfile.py` `validate()` rejects `libcurl/*:with_ssl` other than `openssl`; at run time the versions are compared).
  If they differ, `checkServerCertificate` and requests with an accepted certificate throw a `ConnectionError`; ordinary verified requests keep working.
* `SysMLAPIImplementation::setAcceptedCertificate` is not synchronised: call it before the object is shared between threads.
* `CONNECTION_ERROR_TYPE` has the numbers of `CURLcode` (checked against `curl.h` at compile time in `ConnectionError.cpp`); `PEER_FAILED_VERIFICATION` is 60.

##### sysmlv2check

`sysmlv2check` (`check/`, `BUILD_WITH_CHECK=ON`, requires `BUILD_WITH_PARSING`) checks a SysML v2 text and answers with JSON diagnoses
(`GRAMMATIK`: syntax errors, `LOGIK`: unresolved names / missing required elements / misused keywords (source `SYNTAX`: the text does not parse, e.g. a reserved keyword used as a name), `WARNUNG`: parser warnings, each with line and column where
known). The request and the response are documented in `check/include/sysmlv2/check/Checker.h`; in short:

```json
{ "quelltext": "package P { part x : Unknown; }", "vorgabe": "<optional SysML v2 text the text may refer to>",
  "pflichtelemente": [ { "metaklasse": "PartDefinition", "name": "Vehicle" } ] }
```

With `"modell": true` in the request the response additionally carries `"modell"`: the full model of the text (not of `vorgabe` or the library) as one
SysML v2 API JSON object per element (`"@id"`, `"@type"`, `"declaredName"`, `"ownedRelationship"`, ..., relationships included; the root namespace
is the first entry; also a partial model for a text with syntax errors), `"modellFehler"`, the number of elements that could not be serialized (e.g.
names that are not valid UTF-8) and `"modellUnvollstaendig"`, true if the model was cut at `maxModellElemente` (default 20000; `--max-modell-elemente=N`) or at the
parse deadline. Implied relationships (e.g. the implicit specialization of a `part def` to `Parts::Part`) are not materialized by the parser and therefore
missing. The `"@id"`s are random UUIDs per request; library elements appear only as `{ "@id": ... }` references. Without the flag the response is unchanged. The command line
option `--modell` sets the flag in every request that does not carry it.

All variants share one long-living checking context (`SysMLv2::Check::Checker`): the embedded standard library packages are parsed only when
a text needs them (an `import ISQ::*;`, a `part` needs `Parts`, ...) and are then kept; for every request only the source of the text is
exchanged (`Workspace::replaceSource`). Parsing library files is slow (seconds for the first request that needs `Parts` or `ISQ`/`SI`, then
milliseconds), so keep the process or the module alive.

* C interface: `const char* sysml_pruefe(const char* anfrageJson)` returns the response (UTF-8 JSON, free it with `sysml_freigeben`).
  `sysml_vorwaermen("[\"ISQ\",\"SI\",\"Parts\"]")` loads library packages in advance, `sysml_konfigurieren("{\"maxBytes\":100000,\"maxTiefe\":64}")`
  sets the input limits.
* Command line: `sysmlv2check < request.json > response.json` reads stdin as one request; `sysmlv2check --lines` reads one request per
  line (JSON Lines) and writes one response line per request, keeping the context between the lines (use this from another program).
  `--vorwaermen=ISQ,SI,Parts` loads these packages (and what they import) before the first request; `--max-bytes=N` and `--max-tiefe=N` set the
  input limits (`--max-tokens=`, `--max-kette=`, `--max-operatoren=`, `--max-ms=`, `--max-lade-ms=`, `--max-diagnosen=` too; an unusable number ends the program with exit code 2). An `id` in a request is returned unchanged in its response; only response lines are
  written to stdout.
* Input limits: a `quelltext` or `vorgabe` larger than 100 KB or with more than 20000 tokens (`zuGross`), nesting `{`, `(`, `[` deeper than 64 levels
  (`zuTief`) or with a feature chain / qualified name of more than 64 segments (`zuLang`) is refused before it is parsed, with `"fehler"` set in
  the response. The scan follows the lexer: an unterminated comment or string does not hide anything. As a safety net parsing has a deadline
  (`maxMs`, default 20 s, `zeitueberschreitung`; once for parsing and once for resolving); loading library files is exempt from it, but a
  request may spend at most `maxLadeMs` (default 60 s, also `zeitueberschreitung`) loading packages that are not loaded yet. **Production:** start the
  process with `--vorwaermen=alle` (C interface: `sysml_vorwaermen("[\"*\"]")`), which loads the whole standard library once (about 20-35 s); without it
  the first request that imports many packages needs that long. More than 64 prefix operators in a row (`- - -x`, `not not x`) count as nesting
  (`zuTief`); texts are parsed on a thread with a large stack. At most 200 diagnoses are returned (`maxDiagnosen`), the rest is counted in
  `weitereDiagnosen`. The parser needs far more time for deeply nested
  input than the size suggests and cannot be interrupted, so the host must always run a check where it can be aborted by a timeout.
* Recommended settings for production: a release build (the numbers above are from Debug builds with a Debug ANTLR runtime), the process
  started with `--lines --vorwaermen=alle --max-ms=10000 --max-lade-ms=5000` (the short load limit only makes sense together with
  `--vorwaermen=alle`; an interrupted load is completed by the following requests, but they then answer `zeitueberschreitung` until it is
  done), the host aborts a check that takes much longer than the deadlines (see above), and the host recycles the process regularly (for
  example after some thousand requests or when its memory has grown), because the parser keeps caches.
* Positions (`zeile`, `spalte`): the line is 1-based, the column 0-based and counts Unicode code points (a tab counts 1).
* `vorgabeFehler` in the response lists the syntax errors and unresolved names of the optional `vorgabe` (source `VORGABE`), so that the author
  of an exercise can validate the given text.
* Source levels: the library, the `vorgabe` and the `quelltext` are sources of different levels (`Workspace::setSourceLevel`); a name only
  resolves to elements of the same or a lower level, so a text that defines a package with the name of a library package cannot change what the
  library refers to.
* Operators: at most 256 operators (`+ - * ** and or implies if else ...`) between two `;`, `{` or `}` (`maxOperatoren`, `zuTief`): the parser recurses once per operator of a chain (`1 + 1 + ...`), which overflows small host stacks (V8 in a browser fails at about 3000). Together with the nesting depth and prefix operator limits this keeps every accepted text far below the stack.
* Name resolution (behaviour change): a name in the value expression of a feature (`attribute xUnit : LengthUnit = mRefs#(1);`) is looked up from the namespace that owns the feature, not in the feature itself, as the pilot implementation does. The members the feature has through its own type, and the features nested in it, are no longer visible there; earlier versions found `mRefs` of `LengthUnit` first. Of the references of the standard library, 49 bind differently now (all of the new bindings are those of the pilot's XMI).
* Limits of the parser library itself (`sysmlv2::Workspace`, independent of the limits of this host): a text is rejected (its source has no elements and one syntax error names the limit) if the recursion of the parser gets deeper than 10000 levels (`nesting too deep`; about 3 levels per parenthesis, 6 per package), if its parse tree is deeper than 200000 levels (`text too large for the stack`; a sum, sequence or chain of that many terms), or if the look-ahead of the parser needs more than 1 million units for one decision or 60 per token of the text plus 10 million (`look-ahead budget exceeded`). These are the values for the 512 MB thread that the library parses on; they follow the stack that it gets (128 MB: 10000 and 58000; 32 MB: 6400 and 14600) and, if it has to parse on the calling thread, the stack that is left (1 MB: 201 and 455; WebAssembly: 1 MB assumed). The limits count, they do not measure time. A sum, sequence or chain of 50000 terms, and packages with hundreds of thousands of tokens, are accepted. Details: `filehandling/include/sysmlv2/Workspace.h`.
* Structure check (`STRUKTUR`, category `LOGIK`): `KerML::Entities::validateRepresentation()` (generated by
  `kerml/tools/generate_abstract_syntax.py`, `kerml/src/kerml/model/Representation.cpp`) checks the elements of the `quelltext` (not the
  `vorgabe`, not the library, no derived properties) for missing mandatory references, violated multiplicities and null / duplicate entries.
  Switch: CMake option `SYSMLV2CHECK_VALIDATE_REPRESENTATION` (default ON). The message is `<Class.property>: <problem>`, at most 200
  characters; the diagnoses count against `maxDiagnosen`. Valid models (also the whole standard library as input) produce none; a syntax error
  leaves half-built elements behind, which are not reported again: with a `GRAMMATIK` error or a `LOGIK`/`SYNTAX` diagnosis (keyword misuse) in the text there is no `STRUKTUR` diagnosis, and a missing reference next to an `UNRESOLVED` one is skipped (an alias of an unknown name is exactly one Logik diagnosis). The check does not evaluate OCL constraints (for example `[3..1]`).
  The cost is small (about 0-3 % of a warm request, Debug build).
* Tests: `sysmlv2check-test` (with `BUILD_TESTING=ON`).
  Machine-dependent assertions (parse budget of the library test, `maxParseMillis` wall-clock check, timeout count and RSS growth under forced timeouts, the interrupted library load test) only run when the environment variable `SYSML_ENABLE_PERFORMANCE_TESTS` is set to a non-empty value other than `0`; otherwise they are skipped.
* WebAssembly (Emscripten, tested with emsdk 5.0.2 and Node 24): `check/cmake/build-wasm.sh` runs the Conan install (profile `check/cmake/emscripten.profile`:
  static libraries, `-fwasm-exceptions`, `boost` header-only, `date` header-only, no curl), configures CMake (`check/cmake/Emscripten.cmake`, the same
  variables as the preset `emscripten-check` in `check/cmake/EmscriptenPresets.json`; `-O2`, no LTO) and builds `build/wasm/out/sysmlv2check.js` (ES module,
  `MODULARIZE`/`EXPORT_ES6`, `ENVIRONMENT=web,worker,node`) with `sysmlv2check.wasm` next to it. The standard library is embedded in the module. Exports:
  `sysml_pruefe`, `sysml_freigeben`, `sysml_vorwaermen`, `sysml_konfigurieren`, `malloc`, `free` (and `ccall`, `cwrap`, `UTF8ToString`). There is one stack of 64 MB
  (`STACK_SIZE`), no parse thread (the 512 MB stack thread is only used on other platforms; the nesting limits protect the stack). Use one module instance per
  worker and terminate the worker on a timeout (a check cannot be interrupted). Smoke test: `node check/tests/wasm-smoke.mjs [sysmlv2check.js]` (11 cases:
  valid model, syntax error, `UNRESOLVED`, `PFLICHT`, library import, `STRUKTUR`, invalid requests, limits, parse deadline). Measured with Node 24 (Release `-O2`):
  `.wasm` 4.6 MB raw / 0.95 MB gzip (+16 KB JS), module start 12 ms, `sysml_vorwaermen(["*"])` (whole library, 41 files) 1.9 s, a warm request about 43 ms. Memory: the linear memory starts at 64 MB (`INITIAL_MEMORY`), is 77 MB after the first request, 159 MB with the whole library, and may grow to 1 GB (`MAXIMUM_MEMORY`); `sysml_speicher()` returns its size in bytes (a host can recycle the instance above a threshold). The shadow stack is 16 MB.
  `-flto` makes the module 5 % bigger without being faster.
* Python module / static build: `-DBUILD_PYTHON_MODULE=ON` (needs `BUILD_WITH_CHECK`, `BUILD_SHARED_LIBS=OFF`) builds `sysmlv2check-python`, ONE self-contained
  shared library (`sysmlv2check_native.dll` / `libsysmlv2check_native.so` / `libsysmlv2check_native.dylib`, loaded with ctypes by the Python package `sysmlv2`) with our
  libraries, Boost, ANTLR4 runtime, pugixml, ... linked statically; it exports only the five functions of `sysml_pruefe.h` (`.def` file on Windows, version script on Linux
  with static libstdc++/libgcc, `-exported_symbols_list` on macOS; see `check/python/CMakeLists.txt`). A static build defines `SYSMLV2_STATIC` (empty `*_EXPORT` macros, no
  `__declspec(dllimport)`; the Conan package adds the define for static consumers) and uses position independent code. Install into a wheel directory with
  `cmake --install <build> --component python --prefix <dir>` (subdirectory: `-DSYSMLV2_PYTHON_INSTALL_DIR=...`, default `.`).
  `compiler.runtime=static` (static CRT) makes the Windows DLL independent of MSVCP140/VCRUNTIME140, which CPython does not ship; the import library is in the
  component `python-dev` (not installed by `--component python`). External non-Conan static consumers on Windows must define `SYSMLV2_STATIC` themselves.
  Windows example (short build path because of MAX_PATH):
  ```bash
  conan install . -of C:/b/py -s build_type=Release -s compiler.runtime=static -o "&:shared=False" -o "&:with_online=False" -o "&:with_check=True" -o "&:with_rest=False" -o "&:with_services=False" -b missing -c tools.build:skip_test=True
  cmake -S . -B C:/b/py/build -DCMAKE_TOOLCHAIN_FILE=C:/b/py/build/generators/conan_toolchain.cmake -DBUILD_SHARED_LIBS=OFF -DBUILD_WITH_REST=OFF -DBUILD_WITH_SERVICES=OFF -DBUILD_WITH_ONLINE=OFF -DBUILD_TESTING=OFF -DBUILD_WITH_CHECK=ON -DBUILD_PYTHON_MODULE=ON
  cmake --build C:/b/py/build --config Release --target sysmlv2check-python
  ```

* Rust: `rust/` is a Cargo workspace with the raw bindings `cpp-sysmlv2-sys` and the safe API `cpp-sysmlv2` (import name `sysmlv2`) on top of the
  library `sysmlv2check-python` (see above). Either build that library and set `SYSMLV2_LIB_DIR` to its output directory, or enable the Cargo feature
  `vendored`, which runs CMake from `build.rs` (git checkout and Conan toolchain required, e.g. `cd rust && cargo test --workspace --features cpp-sysmlv2/vendored -j2`).
  CI: `.github/workflows/rust.yml`. Details: [rust/README.md](rust/README.md).

```bash
conan install .. -o with_check=True
conan build ..
echo '{"quelltext":"package P { part def A; part a : A; }"}' | ./out/sysmlv2check
```

## Diagrams as text (`.sysmlg`)

`.sysmlg` is a textual description of diagrams in the graphical notation of SysML v2. The standard defines what a diagram looks like, but no file format
for it: **`.sysmlg` is specific to this project and not part of the OMG standard.** A node or edge is written with the keyword named like its symbol in the
graphical BNF of the standard, containment is written by nesting in `{ }`, and the text inside nodes and compartments is the SysML v2 textual notation.

```
diagram general-view {
    package-with-name-in-tab p1 {
        VehicleModel
        general-view {
            part-def n1 layout (40, 30, 200, 120) {
                «abstract part def» Vehicle
                attributes-compartment {
                    mass : ScalarValues::Real;
                    ^ name : ScalarValues::String;
                    …
                }
            }
            part-def n2 { «part def» Car }
            part-def n3 { «part def» Engine }
            part n4 { «part» engine : Engine [1] }

            subclassification e1 (n2 -> n1)
            composite-feature-membership e2 (n4 -> n2)
        }
    }
}
```

The library translates ("lowers") a diagram into SysML v2 text and reads that text like any other source. The diagram above becomes:

```
package VehicleModel {
    abstract part def Vehicle {
        attribute mass : ScalarValues::Real;
    }
    part def Car :> VehicleModel::Vehicle {
        part engine : Engine [1];
    }
    part def Engine;
}
```

Inherited entries (`^`), ellipses and `layout` produce nothing. As in any SysML v2 text, a name of the standard library only resolves if the library is
loaded and the name is qualified, as `ScalarValues::Real` here, or imported.

What to watch out for when writing a diagram:

* An entry of a text compartment ends with `;`. In the members, variants and directed features compartments the entries are complete textual elements,
  which bring their own `;` or body.
* The ends of an edge are the identifiers written after the keywords (`n1`, `n2`), not the names of the elements. An identifier is used once per file.
* Keywords with hyphens are single words, also inside SysML expressions: `annotation - link` is a subtraction, `annotation-link` is a syntax error.
* Most unnamed elements have no textual form and are reported (`part def` without a name, for example); a usage with a type, `part : T`, works.
* The three import edges need their label: `{ «import» }`, `{ «import»* }` or `{ «import»** }`.
* The checker `sysmlv2check` reads `quelltext` as SysML v2 text and does not accept `.sysmlg` (a diagram gives syntax errors). Check the lowered text of
  `Parser::lowerSysMLv2Graphical` instead.

### Usage

```cpp
SysMLv2::Files::Workspace workspace;
workspace.loadLibrary("resources/sysml.library");                  // the standard library
const size_t source = workspace.addFile("vehicle.sysmlg");         // or addText(text, "vehicle.sysmlg")
workspace.resolve();
for (const auto& error : workspace.errors(source))                 // syntax errors, unsupported constructs, ...
    std::cout << error->getLine() << ':' << error->getColumn() << ' ' << error->description() << '\n';
for (const auto& warning : workspace.unresolvedAsWarnings(source)) // unresolved names are not part of errors()
    std::cout << warning->getLine() << ':' << warning->getColumn() << ' ' << warning->description() << '\n';
std::cout << workspace.loweredText(source);                        // the SysML v2 text of the diagram
const auto elements = workspace.elements(source);
```

* The extension `.sysmlg` selects the diagram reader (`addText`, `addFile`, `loadLibrary`, `Parser::parseFile`); `SourceLanguage::SysMLGraphical` selects
  it for any name. Diagrams and textual sources of one workspace resolve each other.
* Without a workspace: `Parser::parseSysMLv2Graphical(text, sourceName, reportUnresolvedAsWarnings)` builds the model,
  `Parser::lowerSysMLv2Graphical(text, sourceName)` only returns the lowered text and the errors of the diagram.
* Positions of errors and warnings are positions in the diagram. `writeXmi()` writes `x.sysmlg` as `x.sysmlg.sysmlx`.

### Scope

Stage 1 covers the General View:

* Nodes: packages and imported packages; definitions and usages of parts, items, attributes, enumerations and `#`-extended kinds (item and part references
  included); comments, documentation, textual representations; the dot of n-ary dependencies.
* Compartments: general, documentation, packages, members, relationships, features, variants, variant element usages, attributes, enums, items, parts,
  directed features.
* Edges: dependencies (binary and n-ary), annotation links, the three imports, owned membership, subclassification, subsetting, reference subsetting,
  definition, redefinition, composite and noncomposite feature membership.

Ports, connections and the other views are not part of stage 1. A construct that the format reads but the translation does not support (for example the
`unowned-membership` edge, or relationships compartment entries other than `defined by`, `specializes` and `subsets`) is an error that names the key of its
row in the mapping table, for example `(edge:unowned-membership)`. The full list is the data in `filehandling/src/sysmlv2/graphical/GraphicalMapping.cpp`
(pinned as text in `conformance-test/testdata/graphical/mapping-table.golden`); the rules of the translation, including its known gaps in name resolution,
are in [conformance-test/testdata/graphical/lowering/README.md](conformance-test/testdata/graphical/lowering/README.md).

An edge is written `(a -> b)`, and the order matters: `b` is the end at which the head of the symbol (arrowhead, triangle, diamond, circle) is drawn, for
example `subclassification (specific -> general)`, `composite-feature-membership (feature -> owner)`, `owned-membership (member -> namespace)`,
`import (importing -> imported)`. For the links without a head, `a` is the client of `n-ary-dependency-client-link` and the annotation of `annotation-link`.

### Limits

* The lowered text may be at most 8 times as large as the diagram, but 4 MB are always allowed.
* The parse time of a compartment grows with the square of the number of its typed entries. About 9000 entries `a : T [1] = 3;` in one compartment are
  read (roughly 15 s in an optimized build); more are rejected with `look-ahead budget exceeded`.
* The nesting limits of the textual parser apply (see `filehandling/include/sysmlv2/Workspace.h`): with the default parse thread 1666 nested packages are
  accepted, 1667 are rejected with `nesting too deep`.

### For maintainers

The grammar is `filehandling/resources/grammars/SysMLv2Graphical.g4` (it imports `SysMLv2.g4`); deliberate deviations from the graphical BNF are listed
with their reasons in `SysMLv2Graphical.deviations.json`. The generated C++ parser is checked in and contains all imported rules, so
**it has to be regenerated whenever `SysMLv2.g4`, `KerML.g4` or `SysMLv2Graphical.g4` change** (needs Python 3 and Java 11 or later):

```bash
python3 filehandling/tools/generate_graphical_parser.py            # --check only compares
python3 filehandling/tools/check_graphical_grammar.py --self-check
python3 filehandling/tools/check_graphical_grammar.py <path to SysML-graphical-bnf.kgbnf>   # --check compares the manifest
```

The last command compares the grammar with the BNF of the standard (file of the SysML-v2-Release repository, not part of this one) and writes
`SysMLv2Graphical.manifest.json`; `--self-check` checks the grammar against that manifest. CTest has the self-check as `graphical-grammar-check` and the
comparison of the generated parser as `graphical-parser-up-to-date`, both with the label `graphical`, like `conformance-graphical`. A test that cannot run
(no Python 3; for the second one also no Java 11 or no ANTLR jar in `tools/`) is listed as disabled, and the CMake output says why.

# Autors

## Main Authors:

- Moritz Herzog

## Other Authors:

- Tizian Hoffmann
- Pascal Grabowsky

## SysML v2

The SysML v2 Standard is developed and published by the Object Modelling Group (OMG).
