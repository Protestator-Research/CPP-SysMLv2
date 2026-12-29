# Lowering of `.sysmlg` diagrams to the textual notation

These files are the executable specification of the translation "diagram graph to SysML v2 text". The per-element mapping is
the data in `filehandling/include/sysmlv2/graphical/GraphicalMapping.h` (rows and comment rules); this file holds the rules that
apply across rows.

## Files

* `<name>.sysmlg`, `<name>.sysml`, `<name>.facts`: a diagram, the text it is lowered to, and the essential facts of the model of
  that text (one per line, see `conformance-test/src/graphical/ModelFacts.h`).
* `unsupported/<name>.sysmlg`: a diagram that reads without diagnostics but cannot be lowered in stage 1.

Leading comment lines:

```
// rows: <key>, <key>, ...      pairs; keys are MappingRow::key, e.g. edge:import, relationship:defined by
// follows: <table and row>     pairs
// expect: <line> <key>         unsupported files: one line per diagnostic the translation has to report
// reason: <why>                unsupported files
```

A pair names supported rows only. A file in `unsupported/` expects exactly the listed diagnostics, each for an unsupported row,
and nothing else in it is a reason for a diagnostic. `<line>` is the 1-based line of the file on which the offending construct
starts: the keyword of a node or edge, the first token of a compartment entry; for a problem of an `«alias»`, the line of its
node. Of two conflicting constructs it is the later one (second declaration, second annotation link).

**One diagnostic per offending construct** (node, compartment entry, edge or alias name). If several unsupported rows apply to
it, the one with the smallest `MappingRow::precedence` is reported. The order goes from the construct itself (relationship
names, edges at nodes that declare nothing) over the context it is in (enumeration body, variation, directed entry, prefix)
and the names it uses to annotations, aliases and duplicates.

The list of example files and what the unsupported ones expect is pinned in `TestGraphicalMapping.cpp`, the whole mapping
table and the comment rules in `../mapping-table.golden`.

## Comparison

The output of the translation is compared with the expected text token by token. White space and `//` notes are ignored.
Comment blocks `/* ... */` are model elements (or their bodies) and must be equal.

The `.facts` files assert the meaning that the textual listener records: metaclass, owner and short name of the elements,
clients and suppliers of dependencies (in order), targets of subclassification, typing, subsetting, reference subsetting
(also the one of a bare variant reference such as `variant part1;`) and redefinition, imports (owner, form, target,
visibility, recursion), membership visibility (`private`, `protected`), aliases, variant memberships, direction, `end`,
`individual`, `ordered`, `nonunique`, `constant`, `composite` or `referential` (every usage states one of the two), `derived`,
`abstract` (types and features), `variation` (definitions and usages), and annotations with their annotated elements, also
those in the relationship body of a dependency or import (`Comment _ in (import of P) about (import of P)`).

The facts are generated from the parsed expected texts and were checked against the diagrams; they are no independent oracle
for what the textual parser does. Where they state something that no diagram says, it is the convention of the textual
listener: a usage directly in a package is `referential`, so is a variant usage, and an enumeration definition is
`abstract` (it is a variation in SysML, but the listener does not mark it `variation`).

**Not asserted:**

* `snapshot` and `timeslice`;
* multiplicity bounds, values, locale and body texts, and the order of members.

The facts also leave out **every relationship** as an element, and connection, interface and allocation usages are
relationships: that the facts do not list such a usage does not mean that the model lacks it
(`ModelFacts::namedElements()` includes them).

## 1. Owners

The **effective owner** of an element is the namespace whose body it is written in. It is used for placement, for the order of
members and for qualified names.

* An annotation that is written in the body of the annotated element (documentation, textual representation, an unnamed comment
  with one link) has that element as effective owner, even if its node is nested elsewhere: documentation `D` nested in package
  `P` and linked to part `a` is `a::D`.
* An annotation written in the relationship body of a dependency or import is owned by the relationship. It cannot be referenced
  (`reference-to-relationship-annotation`).
* Every other node: the head of its ownership edge, else the node it is nested in, else the root namespace.
* A usage node **nested** in a type node without an edge is a composite feature (unless its own words say otherwise):
  nesting in a type is the graphical form of a composite feature. A usage that a type owns through an `owned-membership`
  edge is referential (§3): the edge shows the membership, not a composition.
* An ownership edge that points elsewhere than the effective owner of an annotation is unsupported
  (`annotation-owned-elsewhere`).

The diagram itself produces no element.

## 2. Members and their order

* The members of a namespace are ordered by the source position of the construct that produces them, whatever their kind and
  wherever it is written: a node by its keyword (also when it is moved by an edge or an annotation link), a compartment entry by
  the entry, a documentation compartment by the compartment, a binary dependency and an import edge by the edge, an n-ary
  dependency by its dot, an alias by its name after `«alias»`.
* Several aliases of a node are written one by one, in the written order.
* A namespace with at least one member has a body `{ ... }`, else it ends with `;`. The same holds for the relationship body of
  dependencies and imports.
* **Several diagrams of a file** are one text: one root namespace, members in file order. Edges may relate nodes of different
  diagrams.
* **Edges written in a nested view**: the place of an edge decides the namespace of a dependency only. Specialization and
  membership edges act on their ends, an import edge is written in its tail, wherever the edge is written.
* Ellipses and `layout` produce nothing. A node or entry marked `^` (inherited) declares nothing; an inherited node with
  compartments, nested elements or aliases is unsupported (`inherited-node-contents`). What is inside such a node, or inside an
  imported package node, is reported with that node only.

## 3. Declarations

* A node is written as the text between `«` and `»`, followed by the declaration, both verbatim.
* A compartment entry of the attributes, enums, items and parts compartments is written as its usage prefix, the keyword of
  the compartment, and the rest. Entries of the features compartment get no keyword, except: after an `end`
  prefix that has no `#` keyword, `ref` is written, whether the feature has a name or not (`end y z : A` is `end y ref z : A`,
  `end : A` is `end ref : A`, `end [2]` is `end ref [2]`; without `ref` the unnamed forms are syntax errors).
  (`individual` and portion keywords are syntax errors in this compartment.)
* **`end` in the members compartment** (`members-end-reference`): an entry with `end` and without element keyword
  (`end x : A;`, `end : A;`, `end x = 3;`) gets `ref` after `end`, in a package too. As written it is a KerML feature without
  name and typing in a package and a syntax error in a definition or usage body.
* **A lone subsetting** (`subsetting-shorthand-reference`): in the body of a definition or usage, `x :> a` without any prefix
  is read as the KerML relationship `subsetting x :> a`: there would be no feature `x`, without any error. An entry of the
  features or members compartment that is a name (no short name) followed by exactly one subsetting (`:>` or `subsets`),
  possibly a multiplicity, and no value is therefore written `ref x :> a` (a keyword-less usage is a reference usage anyway).
  Packages need no `ref`. Among the directed features such an entry is a usage (`in x :> a` needs no `ref`).
  **Known gap, until the textual parser is fixed:** inside the *body* of a textual entry the same form is still lost without
  an error (`x :> a { y :> a; }` is written `ref x :> a { y :> a; }` and the model has no `y`): text is never rewritten.
* **KerML forms** (`kerml-member-in-type-node`): a feature that the textual grammar cannot read as SysML usage (`x ~A`,
  `x chains a.b`, `x featured by A`, `x unions a`, `all x`, `composite x`, `step x`, ...) is no member of a definition or
  usage body. Packages take it as written.
* `derived` (prefix `/`) and `ref` (`*-ref` nodes, noncomposite membership and owned membership of a usage in a type) are inserted at the positions the graph exposes,
  unless the word is there already.
* A variants compartment entry is written as `variant ` and the entry, if the entry names its element kind (`part`, `item`,
  `attribute`, `ref`, `individual`, ... after its prefix):

  | entry | `variants-compartment` | `variant-elementusages-compartment` |
  |-------|------------------------|-------------------------------------|
  | with element keyword (`part p : T;`) | `variant part p : T;` | `variant part p : T;` |
  | bare name (`part1;`) | `variant part1;`, a **reference** to an existing element, not a declaration | unsupported |
  | anything else without keyword (`a : T;`, `c = 3;`, `in d;`, `/ e;`, `f [2];`) | unsupported | unsupported |

  A bare name is a single declared name: a qualified one (`P::x;`) is already a syntax error of the diagram format, and
  `ordered;` declares no name. Among the directed features a variant is `directed-variant`, with element keyword or without.
  The unsupported cases are `variant-without-element-keyword`: the text would be a reference (the new element and its type
  would be lost without an error) or a syntax error, and the compartment of the format names no element kind (Table 4 draws
  `part1 : PartDef1` under the title "variant parts"). A reference counts for no duplicate declaration (but for shadowing, §6).
* A usage node owned by a variation (by nesting or by
  `owned-membership`) gets `variant ` in front of its keyword. The same restrictions hold for nodes as for entries: an
  `enumeration` node (`variant-enum`) and an `extended-usage` node (`variant-extension-keyword`) cannot be variants.
  Definitions, annotations and enumerated values get no `variant`.
* **Enumeration definitions** hold enumerated values and annotations. Enumerated values are the entries of the enums
  compartment, `enum` entries of the members or directed features compartment and `enumeration` nodes that are nested in the
  definition or its owned members. Any word in front of `enum` (`ref`, `end`, `derived`, `in`, `#m`, a `/`) is
  `enum-value-prefix`. A feature membership edge into the definition is `enum-def-other-member`, whatever its tail is.
* A directed features compartment entry is written as `<visibility> <direction> <element>`.
* An `owned-membership` of a usage into a definition or usage that is no variation becomes a feature membership in the text (the
  textual notation has no other membership of a usage in a type), and a **referential** one (SysML 8.2.2.6.2 note 1: a usage
  without an owning type is referential): `ref` is written as for a noncomposite feature membership, unless the usage is
  referential already (`ref`, `*-ref`, attribute, enumeration, `in`/`out`/`inout`, `end`). Definitions, packages and
  annotations owned by the edge, and variants, are written as without this rule.
* A composite membership edge contradicts a referential usage (`ref`, `*-ref`, attribute, enumeration, `in`/`out`/`inout`,
  `end`) and is unsupported (`composite-membership-on-referential-usage`).

## 4. Relationships stated more than once

The same relationship stated more than once is written **once, at the position of its first occurrence**:

* two specialization edges of the same symbol with the same ends;
* a relationships compartment entry and an edge (`defined by` / `definition`, `specializes` / `subclassification`,
  `subsets` / `subsetting`, see `MappingRow::equivalentEdge`), or two entries;
* a client or supplier of an n-ary dependency linked twice; two annotation links with the same ends (they count as one link);
* two import edges with the same ends, symbol and visibility as written in the text (`«import»` equals `«private import»`);
* two imported package nodes with the same name in one owner, and such a node and a `top-level-import` edge from that owner to
  the named package, if the written import is the same (`public` for a nested node);
* two binary dependencies with the same ends, label and namespace.

Names are compared as **normalized qualified names**: white space and quoting do not matter (`'P' :: a` equals `P::a`).
They are compared as written and **not resolved**, so two spellings of one element give two statements: an entry
`defined by X` next to an edge to `P::X` gives `a : X : P::X`, and an imported package node `Q` in `P` next to an import edge
from `P` to its own member `P::Q` gives two imports. The model then holds the relationship twice and nothing is lost; this is
accepted for stage 1.

**Annotations of a dropped repetition** move to the first occurrence; the limit of one annotation per relationship body
(`several-annotations-on-relationship`) applies afterwards. A comment linked to both has one link.

Different relationships are all written. **A declaration is copied verbatim** and never compared with edges or entries: a
specialization written in the declaration and also drawn or listed is written twice (`B :> A, A`, `x : B : B`,
`y :> a :> a`). The model then holds two identical relationships and nothing is lost; this is accepted for stage 1.

## 5. Specializations

* Specialization edges and the entries `defined by`, `subsets` and `specializes` are appended to the declaration of the element
  (the tail of the edge, or the node with the compartment), in the source order of their first occurrence.
* Usage: each one appends its own clause: ` : B` (definition, defined by), ` :> b` (subsetting, subsets), ` ::> b`
  (reference-subsetting), ` :>> b` (redefinition). Several of one kind give several clauses (`x : B : A`).
* Definition: subclassification is one list. If the declaration already has a subclassification part, `, B` is appended, else
  ` :> B` for the first and `, C` for every further one.

## 6. Names

* A reference to an element of the diagram (specialization, dependency end, `about`, `alias ... for`, target of an import edge)
  is its qualified name from the root: the declared names of its effective owners and its own, joined with `::`, each spelled as
  in the declaration (quotes included), not as in an edge.
* The textual parser has no global qualification `$::`. If a namespace around the point of use has a member whose name or short
  name equals the first segment (and is not that segment's element), the case is unsupported (`shadowed-qualified-name`). Names
  are compared normalized (`'P'` equals `P`); nodes, compartment entries, aliases and short names all count as members.
  The body of the element whose declaration receives the clause is **not** around the point of use: `part def T :> P::X` can be
  lowered although `T` has a member `P`. Inherited members are checked as far as the diagram draws them (below).
* For shadowing only (never for duplicates) these count as members too:
  - the names of nodes and entries marked `^`;
  - the name of a bare variant reference (`x;` in a variants compartment): the textual resolver knows the variant usage by the
    name of what it references;
  - the name an unnamed usage node of a variation gets from the first reference subsetting of its declaration (`::> x`,
    `references x`), else from its first `reference-subsetting` edge: the names of the head (such a usage is named by what it
    references, not by what it redefines);
  - the name of an unnamed `perform`, `exhibit` or `include` entry, and of an unnamed entry of a variants compartment, that
    references a feature (`perform x;`, `include use case ::> x;`, `part ::> x;`): the last segment of the reference;
  - with each name that comes from a redefinition or reference (in these rules), the other one of name and short name of
    every element of the diagram that has both and is known by it (the resolver knows the usage under both);
  - for a usage node or entry without a declared name, the name it gets from a redefinition: the last segment after the
    first `:>>` or `redefines` of its declaration, else (nodes) the names of the head of its first redefinition edge. A
    reference subsetting (`::>`, `references`) gives no name. Such a name does not shadow what the element itself redefines
    (several usages may redefine one element), nor, if no sibling has the name too, the targets of its other
    specializations;
  - **inherited members that the diagram draws**: all of the above and the declared members (nodes, entries, aliases) of
    every node that the namespace specializes, directly or indirectly, by a specialization edge (`subclassification`,
    `definition`, `subsetting`, `reference-subsetting`, `redefinition`) or by a supported relationships compartment entry
    whose target is a node of the diagram. Cycles of specializations are followed once.
* **Known gap of stage 1: names the graph does not expose.** The other name (name or short name) of a redefined or referenced
  element that the diagram does not declare, such as a library element: `perform s;` naming a feature `<s> a` of a library
  also makes the usage known as `a`. A short form written in the body of a textual element (`render x;`, `require x;`,
  `perform x;` inside `action def D { ... }`) names a member of that body only; no name is generated there.
* **Known gaps of stage 1: what is inherited otherwise is not considered** (specializations written in a declaration's text,
  types that are not in the diagram), and neither are the members that only the body of a textual entry declares.
* **Known gap of stage 1: imports are not considered.** A member that a namespace gets by an import can shadow a name too
  (`package Q { private import R::*; part a : P::X; }` with `R::P::X` types `a` by `R::P::X`, without any diagnostic).
* **Duplicate declarations**: two members of one namespace (nodes, compartment entries, aliases, named dependencies) with the
  same normalized name or short name are unsupported (`duplicate-declaration`), also when they are meant to show one element. Names that only follow
  from a redefinition or reference (`:>> x`) are no declared names.
* Text taken from the diagram (declarations, entries) is never rewritten. Quoted names and words that are keywords of the
  `.sysmlg` format only (`layout`, `definition`, ...) are names like any other.
* An alias `«alias» Q::A` is declared in the namespace `Q` (a qualified name from the root, declared by a package, definition
  or usage node; an annotation is no namespace) as
  `alias A for <element>;`, an alias without qualifier in the effective owner of the node.

## 7. Imports

* An edge `(a -> b)` is written in the body of `a`: `import` as `b`, `top-level-import` as `b::*`, `recursive-import` as
  `b::**`, with the visibility of the label. **Without a written visibility it is `private`**: the standard requires the
  visibility to be written and `private` is the default of the abstract syntax.
* An imported package node shows the import of the package named by its **declared name**, as written (a short name is not part
  of the import: `<q> Q` gives `Q::*`). It is written in its effective owner as `public import Q::*;` when nested, because
  Table 3 writes an undecorated imported package this way, and as `private import Q::*;` in the root namespace, because imports
  of a root namespace must be private. `«private»` of Table 3 cannot be written in the format.

## 8. Dependencies

* `dependency <name> from <clients> to <suppliers>;`; without a name `dependency <clients> to <suppliers>;` (the textual parser
  rejects `from` without a name). Clients and suppliers of an n-ary dependency are in the source order of the links.
* It is written in the namespace of the node in which the edge or the dot is written, else in the root namespace.

## 9. Annotations

Comments follow `commentRule(identified, links, onRelationship)`; `links` counts different annotated elements.

| name | annotated | text | written in |
|------|-----------|------|------------|
| yes | nothing | `comment N` | effective owner |
| yes | one or several elements | `comment N about a, b` (order of the links) | effective owner |
| yes | one relationship | `comment N` | its relationship body |
| yes | several, a relationship among them | unsupported | |
| no | nothing | bare | effective owner |
| no | one element | bare | its body |
| no | one relationship | bare | its relationship body |
| no | several | unsupported | |

"Bare" is the comment block without keyword; `locale "x"` precedes the block in every form. An unnamed comment with one link to
an element without body (another annotation) is unsupported (`annotation-on-annotation`).

* Documentation: `doc <name>? <locale>? /* */` in the body of the annotated element.
* Textual representation: `rep <name> language "x" /* */` in the body of the annotated element; **without a name the keyword
  `rep` is left out** (`language "x" /* */`), the textual parser rejects `rep language`.
* The annotated element is a dependency (or n-ary dot) or an import: the annotation is written, without `about`, in its
  relationship body, which holds one annotation. No other edge can be annotated.

## 10. Names that do not exist

An unnamed element is lowered only if the textual notation has a form for it (`package;`, `part : T;`, `part [2];`, a bare
comment). It can never be referenced, so it cannot be the end of an edge that needs its name.

## 11. What the graph does not expose

The lowering (`filehandling/src/sysmlv2/graphical/DiagramLowering.cpp`) works from the graph alone; where it inserts `ref`,
`derived` or a compartment keyword it computes the place from the positions of the prefix words. One thing is missing:

* an insertion point for the direction of a directed features entry after `variant` (`directed-variant`): the graph says
  that the entry is a variant (`TextualElement::isVariant`) but not where `variant in part x;` would have to be split.
