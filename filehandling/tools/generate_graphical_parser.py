#!/usr/bin/env python3
"""Generates the C++ parser of the graphical notation from SysMLv2Graphical.g4.

The files in filehandling/src/sysmlv2/graphical/parser and filehandling/include/sysmlv2/graphical/parser are exactly
what this script writes. Do not edit them by hand; change the grammar (or this script) and run it again. This is also
necessary after every change of SysMLv2.g4 or KerML.g4, because the graphical parser contains all imported rules.
The two directories must not contain any other file; other files are reported, but never deleted.

Usage:
    generate_graphical_parser.py [--java JAVA] [--jar ANTLR_JAR] [--check]

With --check nothing is written and the exit code is 1 if the files on disk differ from a fresh generation or if the
directories contain files that are not generated.
"""

import argparse
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

REPOSITORY_ROOT = Path(__file__).resolve().parents[2]

# Relative to the repository root: ANTLR writes this path into the "Generated from" line of every file.
GRAMMAR_DIRECTORY = "filehandling/resources/grammars"
GRAMMAR_NAME = "SysMLv2Graphical"

INCLUDE_PREFIX = "sysmlv2/graphical/parser"
HEADER_DIRECTORY = REPOSITORY_ROOT / "filehandling" / "include" / INCLUDE_PREFIX
SOURCE_DIRECTORY = REPOSITORY_ROOT / "filehandling" / "src" / INCLUDE_PREFIX

DEFAULT_JAR = REPOSITORY_ROOT / "tools" / "antlr-4.13.2-complete.jar"
EXPORT_MACRO = "SYSMLV2FILE_EXPORT"

CLASS_SUFFIXES = ("Lexer", "Parser", "Listener", "BaseListener", "Visitor", "BaseVisitor")
HEADER_NAMES = [f"{GRAMMAR_NAME}{suffix}.h" for suffix in CLASS_SUFFIXES]
SOURCE_NAMES = [f"{GRAMMAR_NAME}{suffix}.cpp" for suffix in CLASS_SUFFIXES]
DATA_NAMES = [f"{GRAMMAR_NAME}{suffix}" for suffix in (".interp", ".tokens", "Lexer.interp", "Lexer.tokens")]


def target_path(name):
    """Returns the final place of a generated file."""
    return (HEADER_DIRECTORY if name.endswith(".h") else SOURCE_DIRECTORY) / name


def run_antlr(java, jar, output_directory):
    """Runs the ANTLR tool from the repository root and writes its results into output_directory."""
    command = [
        java, "-jar", str(jar),
        "-Dlanguage=Cpp", "-listener", "-visitor",
        f"-DexportMacro={EXPORT_MACRO}",
        "-lib", GRAMMAR_DIRECTORY,
        "-Xexact-output-dir", "-o", str(output_directory),
        f"{GRAMMAR_DIRECTORY}/{GRAMMAR_NAME}.g4",
    ]
    try:
        result = subprocess.run(command, cwd=REPOSITORY_ROOT, check=False)
    except OSError as error:
        sys.exit(f"error: cannot run '{java}': {error}")
    if result.returncode != 0:
        sys.exit(f"error: ANTLR failed with exit code {result.returncode}")


def adjust(name, content):
    """Applies the adjustments that the checked-in parsers of this project also carry.

    Exits with an error if the generated code does not have the expected form, so that a different output of ANTLR cannot
    silently end up unadjusted.
    """
    content = content.replace(b"\r\n", b"\n")
    if not name.endswith((".h", ".cpp")):
        return content

    # The generated files include each other by file name; the project uses paths below the include directory.
    for header in HEADER_NAMES:
        content = content.replace(f'#include "{header}"'.encode(),
                                  f"#include <{INCLUDE_PREFIX}/{header}>".encode())
    if re.search(rf'#\s*include\s*"{GRAMMAR_NAME}'.encode(), content):
        sys.exit(f"error: {name}: an include of a generated header was not rewritten; adjust() does not match the "
                 "ANTLR output")

    # The semantic predicate functions of left-recursive rules do not use their parameter _localctx, which is an error
    # with -Wextra -Werror. precpred() ignores its context argument, so passing _localctx does not change the parser.
    if name.endswith("Parser.cpp"):
        content, replacements = re.subn(rb"\breturn precpred\(_ctx, ", b"return precpred(_localctx, ", content)
        has_predicate_function = re.search(rb"\w+Sempred\(", content) is not None
        if has_predicate_function and replacements == 0:
            sys.exit(f"error: {name}: semantic predicate functions found, but no 'return precpred(_ctx, N);' to "
                     "replace; adjust() does not match the ANTLR output")
        if re.search(rb"\breturn\s+(?:this->)?precpred\s*\(\s*_ctx\b", content):
            sys.exit(f"error: {name}: a 'return precpred(_ctx, ...)' was not replaced; adjust() does not match the "
                     "ANTLR output")
    return content


def generate(java, jar):
    """Returns the adjusted generated files as a dictionary from file name to content."""
    with tempfile.TemporaryDirectory(prefix="sysmlv2graphical-") as temporary:
        output_directory = Path(temporary)
        run_antlr(java, jar, output_directory)

        expected = set(HEADER_NAMES + SOURCE_NAMES + DATA_NAMES)
        produced = {path.name for path in output_directory.iterdir()}
        if produced != expected:
            sys.exit(f"error: unexpected ANTLR output; missing: {sorted(expected - produced)}, "
                     f"additional: {sorted(produced - expected)}")

        return {name: adjust(name, (output_directory / name).read_bytes()) for name in sorted(expected)}


def is_up_to_date(path, content):
    """Compares a file with the generated content. Line endings converted by a checkout are not a difference."""
    return path.is_file() and path.read_bytes().replace(b"\r\n", b"\n") == content


def unexpected_files():
    """Returns the files in the two target directories that are not generated by this script."""
    expected = {target_path(name) for name in HEADER_NAMES + SOURCE_NAMES + DATA_NAMES}
    return sorted(path for directory in (HEADER_DIRECTORY, SOURCE_DIRECTORY) for path in directory.rglob("*")
                  if not path.is_dir() and path not in expected)


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--java", default="java", help="java executable (default: %(default)s)")
    parser.add_argument("--jar", type=Path, default=DEFAULT_JAR, help="ANTLR tool jar (default: %(default)s)")
    parser.add_argument("--check", action="store_true", help="write nothing, fail if the files are out of date")
    arguments = parser.parse_args()

    # ANTLR runs in the repository root, so paths given relative to the caller's directory have to be resolved first.
    jar = arguments.jar.resolve()
    if not jar.is_file():
        sys.exit(f"error: ANTLR jar not found: {jar}")
    java = os.path.abspath(arguments.java) if os.path.dirname(arguments.java) else arguments.java

    files = generate(java, jar)
    outdated = [(target_path(name), content) for name, content in files.items()
                if not is_up_to_date(target_path(name), content)]
    unexpected = unexpected_files()
    for path in unexpected:
        print(f"not a generated file: {path.relative_to(REPOSITORY_ROOT)}", file=sys.stderr)

    if arguments.check:
        for path, _ in outdated:
            print(f"out of date: {path.relative_to(REPOSITORY_ROOT)}", file=sys.stderr)
        if outdated or unexpected:
            return 1
        print("The generated graphical parser is up to date.")
        return 0

    for path, content in outdated:
        try:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(content)
        except OSError as error:
            sys.exit(f"error: cannot write {path}: {error.strerror}")
        print(f"written: {path.relative_to(REPOSITORY_ROOT)}")
    print(f"{len(outdated)} file(s) written.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
