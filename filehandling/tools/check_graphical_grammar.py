#!/usr/bin/env python3
"""Check SysMLv2Graphical.g4 against the graphical BNF of the SysML v2 standard.

Usage: check_graphical_grammar.py <path-to-SysML-graphical-bnf.kgbnf> [--check]
       check_graphical_grammar.py --self-check

Without --check the pinned manifest SysMLv2Graphical.manifest.json is written.
With --check the manifest on disk is compared with the expected content instead.
--self-check needs no file of the standard: the production names (and which of them are drawn as a symbol) are taken
from the manifest, all checks below run against them, and the grammar has to give exactly the pinned mapping. It cannot
notice that the BNF of the standard differs from the one the manifest was written from.
In all modes the exit code is non-zero if a check fails.

The checks are (deliberate exceptions are listed in SysMLv2Graphical.deviations.json):
  * every production of the clauses in scope has a parser rule, and every parser rule has a production;
  * the rule of every production that is drawn as a symbol starts with a keyword spelled exactly like it;
  * parser rules of the graphical grammar contain no string literals (they would silently create tokens);
  * every rule of the graphical grammar is reachable from `diagram_file`;
  * no rule or token replaces one of SysMLv2.g4 or KerML.g4 unless it is an intended override;
  * an intended override equals the original rule with NAME replaced by name_or_graphical_keyword, which is
    NAME plus exactly the new single-word keywords; `sysml_name` itself keeps all alternatives of the
    original and contains every new single-word keyword;
  * no other reachable rule reads a name as NAME;
  * no new token repeats a literal of an imported token;
  * GMALFORMED_KEYWORD lists every hyphenated keyword.

Apart from the overrides, the right-hand sides of productions and rules are not compared.
"""

import hashlib
import json
import re
import sys
from pathlib import Path

GRAMMAR_DIRECTORY = Path(__file__).resolve().parents[1] / "resources" / "grammars"
GRAPHICAL_GRAMMAR = GRAMMAR_DIRECTORY / "SysMLv2Graphical.g4"
TEXTUAL_GRAMMARS = [GRAMMAR_DIRECTORY / "SysMLv2.g4", GRAMMAR_DIRECTORY / "KerML.g4"]
DEVIATIONS = GRAMMAR_DIRECTORY / "SysMLv2Graphical.deviations.json"
MANIFEST = GRAMMAR_DIRECTORY / "SysMLv2Graphical.manifest.json"

# Words that ANTLR does not accept as rule names.
ANTLR_RESERVED = {
    "catch", "channels", "finally", "fragment", "grammar", "import", "lexer", "locals", "mode",
    "options", "parser", "returns", "throws", "tokens",
}

START_RULE = "diagram_file"
GUARD_TOKEN = "GMALFORMED_KEYWORD"
# Productions that are not drawn as a symbol although their rule starts with a keyword token. Every other rule that does
# has to be in the symbols, so that a symbol cannot drop out of the pinned manifest (and its keyword go unchecked).
KEYWORD_RULES_WITHOUT_SYMBOL = {"language-string", "relationship-name"}
NAME_RULE = "sysml_name"
KEYWORD_NAME_RULE = "name_or_graphical_keyword"

# The sections of the deviations file. All but the first two are lists of entries with a reason.
SECTIONS = (
    "description", "scope_clauses",
    "intended_overrides", "renamed_rules", "added_rules", "unreachable_rules", "omitted_productions",
    "changed_productions", "kgbnf_typo_fixes", "inherited_limitations", "lexical_limitations",
    "unnamed_elements_without_textual_equivalent",
)

CLAUSE_LINE = re.compile(r"^//\s*Clause\s+([0-9.]+)\s")
PRODUCTION_LINE = re.compile(r"^([a-z][a-z0-9-]*)\s*=")

# The lexical elements of an ANTLR grammar. Braces (actions) are matched separately because they nest.
GRAMMAR_TOKEN = re.compile(
    r"(?P<skip>\s+|//[^\n]*|/\*.*?\*/)"
    r"|(?P<literal>'(?:\\.|[^'\\\n])*')"
    r"|(?P<set>\[(?:\\.|[^\]\\])*\])"
    r"|(?P<word>[A-Za-z_]\w*)"
    r"|(?P<symbol>->|::|\+=|\.\.|[:;|()?*+~.=<>#,@{}])",
    re.DOTALL,
)


class GrammarError(Exception):
    """A grammar contains something this script cannot read."""


def tokenize(path):
    """Return the lexical elements of a grammar as (kind, text) pairs. An action `{...}` is one element."""
    text = path.read_text(encoding="utf-8")
    tokens = []
    position = 0
    depth = 0
    action_start = 0
    while position < len(text):
        match = GRAMMAR_TOKEN.match(text, position)
        if not match and depth:
            position += 1  # any character may occur inside an action
            continue
        if not match:
            line = text.count("\n", 0, position) + 1
            raise GrammarError(f"{path.name}:{line}: cannot read {text[position:position + 20]!r}")
        position = match.end()
        kind, value = match.lastgroup, match.group()
        if value == "{":
            if depth == 0:
                action_start = match.start()
            depth += 1
        elif value == "}" and depth:
            depth -= 1
            if depth == 0:
                tokens.append(("action", text[action_start:position]))
        elif not depth and kind != "skip":
            tokens.append((kind, value))
    if depth:
        raise GrammarError(f"{path.name}: unbalanced braces")
    return tokens


def read_rules(path):
    """Return {rule name: [(kind, text), ...]} with the right-hand side of every rule of an ANTLR grammar."""
    tokens = tokenize(path)
    rules = {}
    index = 0

    def value(at):
        return tokens[at][1] if at < len(tokens) else None

    def kind(at):
        return tokens[at][0] if at < len(tokens) else None

    def fail(what):
        context = " ".join(text for _, text in tokens[index:index + 8])
        raise GrammarError(f"{path.name}: {what}: {context}")

    while index < len(tokens):
        word = value(index)
        if word in ("grammar", "import", "mode") or (word in ("lexer", "parser") and value(index + 1) == "grammar"):
            while index < len(tokens) and value(index) != ";":
                index += 1
            index += 1
        elif word == "@" or word in ("options", "tokens", "channels"):
            while index < len(tokens) and kind(index) != "action":
                index += 1
            index += 1
        elif word in ("catch", "finally"):
            index += 3 if word == "catch" else 2
        else:
            if word == "fragment":
                index += 1
            if kind(index) != "word":
                fail("statement is not understood")
            name = value(index)
            index += 1
            # Arguments, returns, locals, throws, options and @init/@after stand between the name and the colon.
            while value(index) != ":":
                if kind(index) in ("set", "action") or value(index) in ("returns", "locals", "options", "@"):
                    index += 1
                elif value(index) in ("init", "after") and value(index - 1) == "@":
                    index += 1
                elif value(index) == "throws":
                    index += 2
                    while value(index) in (",", "."):
                        index += 2
                else:
                    fail(f"rule `{name}` is not understood")
            index += 1
            body = []
            while index < len(tokens) and value(index) != ";":
                body.append(tokens[index])
                index += 1
            if index == len(tokens):
                fail(f"rule `{name}` does not end")
            index += 1
            if name in rules:
                raise GrammarError(f"{path.name}: rule `{name}` is defined twice")
            rules[name] = body
    return rules


def read_productions(text, clauses):
    """Return ({clause: [production names]}, names of the productions that are drawn as a symbol)."""
    productions = {clause: [] for clause in clauses}
    symbols = set()
    current = None
    name = None
    for line in text.splitlines():
        clause = CLAUSE_LINE.match(line)
        if clause:
            current = clause.group(1)
            name = None
            continue
        production = PRODUCTION_LINE.match(line)
        if production:
            name = production.group(1) if current in productions else None
            if name and name not in productions[current]:
                productions[current].append(name)
        if name and "<img " in line:
            symbols.add(name)
    return productions, symbols


def words(body):
    """The names of the rules and tokens that a right-hand side refers to (labels included)."""
    return {text for kind, text in body if kind == "word"}


def literals(body):
    """The literals of a right-hand side without quotes, with \\uXXXX escapes decoded."""
    decode = lambda match: chr(int(match.group(1), 16))
    return [re.sub(r"\\u([0-9A-Fa-f]{4})", decode, text[1:-1]) for kind, text in body if kind == "literal"]


def alternatives(body):
    """The top-level alternatives of a right-hand side."""
    result = [[]]
    depth = 0
    for _, text in body:
        depth += {"(": 1, ")": -1}.get(text, 0)
        if text == "|" and depth == 0:
            result.append([])
        else:
            result[-1].append(text)
    return {" ".join(alternative) for alternative in result}


def is_parser_rule(name):
    return name[0].islower()


def reachable_rules(rules, start):
    seen = set()
    pending = [start]
    while pending:
        name = pending.pop()
        if name not in seen and name in rules:
            seen.add(name)
            pending.extend(words(rules[name]))
    return seen


def check_names(productions, deviations, graphical, textual, errors):
    """Compare production and rule names. Return {clause: {production: rule or None}}."""
    overrides = {entry["rule"] for entry in deviations["intended_overrides"]}
    renamed = {entry["production"]: entry["rule"] for entry in deviations["renamed_rules"]}
    added = {entry["rule"] for entry in deviations["added_rules"]}
    omitted = {entry["production"] for entry in deviations["omitted_productions"]}

    mapping = {}
    expected_rules = set()
    for clause, names in productions.items():
        mapping[clause] = {}
        for production in names:
            if production in omitted:
                mapping[clause][production] = None
                continue
            rule = production.replace("-", "_")
            if rule in textual or rule in ANTLR_RESERVED:
                if renamed.get(production) != rule + "_graphical":
                    errors.append(f"`{production}` collides and needs a renamed_rules entry `{rule}_graphical`")
                rule += "_graphical"
            elif production in renamed:
                errors.append(f"`{production}` is listed as renamed but its name does not collide")
            mapping[clause][production] = rule
            expected_rules.add(rule)
            if rule not in graphical:
                errors.append(f"missing rule `{rule}` for production `{production}` (clause {clause})")

    for name in sorted(omitted):
        if name.replace("-", "_") in graphical and name.replace("-", "_") not in textual:
            errors.append(f"production `{name}` is listed as omitted but has a rule")
    for rule in sorted(graphical):
        if is_parser_rule(rule) and rule not in expected_rules | added | overrides:
            errors.append(f"extra rule `{rule}` without a production or deviation entry")
    for rule in sorted(added):
        if rule not in graphical:
            errors.append(f"added rule `{rule}` does not exist")
    return mapping


def check_keyword_spelling(mapping, symbols, graphical, textual, errors):
    """The rule of a production drawn as a symbol starts with the keyword spelled like it, unconditionally."""
    merged = {**textual, **graphical}
    for rules in mapping.values():
        for production, rule in rules.items():
            if rule not in graphical:
                continue
            if production not in symbols:
                first = graphical[rule][0][1] if graphical[rule] else ""
                if (first.startswith(("KEYWORD_", "GKEYWORD_")) and first in merged
                        and production not in KEYWORD_RULES_WITHOUT_SYMBOL):
                    errors.append(f"rule `{rule}` starts with a keyword, but `{production}` is not among the symbols")
                continue
            body = graphical[rule]
            first = body[0][1] if body else None
            spelled = (first in merged and not is_parser_rule(first)
                       and [text for _, text in merged[first]] == [f"'{production}'"])
            optional = len(body) > 1 and body[1][1] in ("?", "*")
            if not spelled or optional or len(alternatives(body)) != 1:
                errors.append(f"rule `{rule}` does not start with the mandatory keyword '{production}'")


def check_literals(graphical, errors):
    for name, body in graphical.items():
        if is_parser_rule(name):
            for literal in literals(body):
                errors.append(f"parser rule `{name}` contains the string literal '{literal}'; define a token")


def check_reachability(deviations, graphical, textual, errors):
    merged = {**textual, **graphical}
    reachable = reachable_rules(merged, START_RULE)
    allowed = {entry["rule"] for entry in deviations["unreachable_rules"]}
    for name in sorted(graphical):
        if is_parser_rule(name) and name not in reachable and name not in allowed:
            errors.append(f"rule `{name}` is not reachable from {START_RULE}")
    for name in sorted(allowed):
        if name not in graphical or name in reachable:
            errors.append(f"unreachable_rules lists `{name}`, which is reachable or does not exist")
    for name in sorted(reachable):
        if name not in (NAME_RULE, KEYWORD_NAME_RULE) and is_parser_rule(name) and "NAME" in words(merged[name]):
            errors.append(f"rule `{name}` reads a name as NAME, so the new keywords are excluded there")


def check_overrides(deviations, graphical, textual, new_keywords, errors):
    overrides = {entry["rule"] for entry in deviations["intended_overrides"]}
    for name in sorted(set(graphical) & set(textual)):
        if name not in overrides:
            errors.append(f"`{name}` replaces a rule or token of the textual grammar without being intended")
    for name in sorted(overrides):
        if name not in graphical or name not in textual:
            errors.append(f"intended override `{name}` does not override anything")
        elif name != NAME_RULE:
            expected = [KEYWORD_NAME_RULE if text == "NAME" else text for _, text in textual[name]]
            if [text for _, text in graphical[name]] != expected:
                errors.append(f"override `{name}` differs from the textual rule "
                              f"with NAME replaced by {KEYWORD_NAME_RULE}")

    words_of_new_keywords = {token for literal, token in new_keywords if re.fullmatch(r"[A-Za-z_]\w*", literal)}
    if KEYWORD_NAME_RULE not in graphical:
        errors.append(f"the rule `{KEYWORD_NAME_RULE}` is missing")
    elif alternatives(graphical[KEYWORD_NAME_RULE]) != {"NAME"} | words_of_new_keywords:
        errors.append(f"`{KEYWORD_NAME_RULE}` must be NAME plus exactly the new single-word keywords")

    if NAME_RULE not in graphical:
        errors.append(f"the override of `{NAME_RULE}` is missing")
        return
    own = alternatives(graphical[NAME_RULE])
    for alternative in sorted(alternatives(textual[NAME_RULE]) - own):
        errors.append(f"`{NAME_RULE}` lost the alternative {alternative} of the textual grammar")
    for literal, token in sorted(new_keywords):
        if re.fullmatch(r"[A-Za-z_]\w*", literal) and token not in own:
            errors.append(f"`{NAME_RULE}` does not contain the new keyword {token} ('{literal}')")


def check_tokens(graphical, textual, errors):
    """Check literals and the guard token. Return the (literal, token) pairs of the new keywords."""
    imported = {literal: name for name, body in textual.items() if not is_parser_rule(name)
                for literal in literals(body) if alternatives(body) >= {f"'{literal}'"}}
    new = [(literal, name) for name, body in graphical.items()
           if not is_parser_rule(name) and name != GUARD_TOKEN for literal in literals(body)]
    for literal, token in sorted(new):
        if literal in imported:
            errors.append(f"token {token} repeats the imported token {imported[literal]} ('{literal}')")

    hyphenated = {literal for literal, _ in new if re.fullmatch(r"\w+(-\w+)+", literal)}
    guard = graphical.get(GUARD_TOKEN)
    if guard is None:
        errors.append(f"the token {GUARD_TOKEN} is missing")
        return new
    listed = literals(guard)
    for literal in sorted(hyphenated - set(listed)):
        errors.append(f"{GUARD_TOKEN} does not list '{literal}'")
    for literal in sorted(set(listed) - hyphenated):
        errors.append(f"{GUARD_TOKEN} lists '{literal}', which is no hyphenated keyword")
    expected = ["(", *" | ".join(f"'{literal}'" for literal in listed).split(" "), ")", "[a-zA-Z0-9_]", "+"]
    if [text for _, text in guard] != expected:
        errors.append(f"{GUARD_TOKEN} must have the form ('...' | '...') [a-zA-Z0-9_]+")
    for name, body in graphical.items():
        if is_parser_rule(name) and GUARD_TOKEN in words(body):
            errors.append(f"parser rule `{name}` must not use {GUARD_TOKEN}")
    return new


def check(productions, symbols, deviations):
    """Return (list of error messages, {clause: {production: rule or None}})."""
    errors = []
    graphical = read_rules(GRAPHICAL_GRAMMAR)
    textual = {}
    for path in TEXTUAL_GRAMMARS:
        for name, body in read_rules(path).items():
            # SysMLv2.g4 comes first and overrides KerML.g4.
            textual.setdefault(name, body)

    all_productions = {name for names in productions.values() for name in names}
    changed = [entry.get("production") for entry in deviations["changed_productions"]]
    for production in sorted({name for name in changed if changed.count(name) > 1}):
        errors.append(f"deviations/changed_productions: more than one entry for `{production}`")

    for key, entries in deviations.items():
        if key in ("description", "scope_clauses"):
            continue
        for entry in entries:
            if not entry.get("reason"):
                errors.append(f"deviations/{key}: entry without reason: {entry}")
            if "production" in entry and entry["production"] not in all_productions:
                errors.append(f"deviations/{key}: unknown production `{entry['production']}`")

    mapping = check_names(productions, deviations, graphical, textual, errors)
    check_keyword_spelling(mapping, symbols, graphical, textual, errors)
    check_literals(graphical, errors)
    check_reachability(deviations, graphical, textual, errors)
    new_keywords = check_tokens(graphical, textual, errors)
    check_overrides(deviations, graphical, textual, new_keywords, errors)
    return errors, mapping


def load_json(path):
    """The content of a JSON file; a ValueError names the file."""
    text = path.read_text(encoding="utf-8")
    try:
        return json.loads(text)
    except ValueError as error:
        raise ValueError(f"{path.name}: {error}") from None


def read_deviations():
    """Return the deviations file, or None (after reporting why) if a section is missing."""
    deviations = load_json(DEVIATIONS)
    missing = [section for section in SECTIONS if section not in deviations]
    for section in missing:
        print(f"error: {DEVIATIONS.name}: the section `{section}` is missing", file=sys.stderr)
    return None if missing else deviations


def read_manifest():
    """Return ({clause: {production: rule or None}}, symbols) of the manifest; ValueError if it has another form."""
    manifest = load_json(MANIFEST)
    clauses = manifest.get("clauses") if isinstance(manifest, dict) else None
    if not isinstance(clauses, dict) or not all(isinstance(rules, dict) for rules in clauses.values()):
        raise ValueError(f"{MANIFEST.name}: `clauses` is missing or not an object of objects")
    symbols = manifest.get("symbols")
    if not isinstance(symbols, list) or not all(isinstance(name, str) for name in symbols):
        raise ValueError(f"{MANIFEST.name}: `symbols` is missing or not a list of names")
    return clauses, set(symbols)


def self_check():
    """Check the grammar against the manifest and the deviations file only."""
    try:
        deviations = read_deviations()
        if deviations is None:
            return 1
        pinned, symbols = read_manifest()
    except (OSError, ValueError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 1
    productions = {clause: list(rules) for clause, rules in pinned.items()}
    try:
        errors, mapping = check(productions, symbols, deviations)
    except GrammarError as error:
        print(f"error: {error}", file=sys.stderr)
        return 1
    if sorted(pinned) != sorted(deviations["scope_clauses"]):
        errors.append(f"the clauses of {MANIFEST.name} are not the scope_clauses of {DEVIATIONS.name}")
    if not symbols:
        errors.append(f"{MANIFEST.name} lists no symbols")
    for name in sorted(symbols - {name for names in productions.values() for name in names}):
        errors.append(f"{MANIFEST.name}: the symbol `{name}` is no production")
    for clause, rules in pinned.items():
        for production, rule in rules.items():
            if mapping[clause][production] != rule:
                errors.append(f"`{production}` is pinned to the rule `{rule}`, the grammar and the deviations "
                              f"give `{mapping[clause][production]}`")

    for error in errors:
        print(f"error: {error}", file=sys.stderr)
    count = len({name for names in productions.values() for name in names})
    mapped = len({rule for rules in mapping.values() for rule in rules.values() if rule})
    print(f"self-check: {count} productions in the manifest, {mapped} mapped to rules, {len(errors)} errors")
    return 1 if errors else 0


def main(arguments):
    if arguments == ["--self-check"]:
        return self_check()
    check_only = "--check" in arguments
    paths = [argument for argument in arguments if argument != "--check"]
    if len(paths) != 1 or "--self-check" in paths:
        print(__doc__, file=sys.stderr)
        return 2

    source = Path(paths[0])
    data = source.read_bytes()
    deviations = read_deviations()
    if deviations is None:
        return 1
    productions, symbols = read_productions(data.decode("utf-8"), deviations["scope_clauses"])
    try:
        errors, mapping = check(productions, symbols, deviations)
    except GrammarError as error:
        print(f"error: {error}", file=sys.stderr)
        return 1
    for clause, names in productions.items():
        if not names:
            errors.append(f"no productions found for clause {clause}")

    manifest = {
        "source": "SysML v2 graphical BNF (bnf/SysML-graphical-bnf.kgbnf of the SysML-v2-Release repository)",
        "sha256": hashlib.sha256(data).hexdigest(),
        "clauses": mapping,
        "symbols": sorted(symbols & {name for names in productions.values() for name in names}),
    }
    content = json.dumps(manifest, indent=2) + "\n"

    if check_only:
        if not MANIFEST.exists() or MANIFEST.read_text(encoding="utf-8") != content:
            errors.append(f"{MANIFEST.name} is missing or out of date")
    elif not errors:
        MANIFEST.write_text(content, encoding="utf-8")

    for error in errors:
        print(f"error: {error}", file=sys.stderr)

    count = len({name for names in productions.values() for name in names})
    mapped = len({rule for rules in mapping.values() for rule in rules.values() if rule})
    action = "checked" if check_only else ("not written" if errors else "written")
    print(f"{count} productions in scope, {mapped} mapped to rules, {len(errors)} errors; manifest {action}")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
