// rows: construct:alias-qualified, construct:alias-unqualified
// follows: Table 4, rows 'Name Compartment - Definition' and '- Usage (abstract)'
package P {
    alias PartDefAlias1 for PartDef1;
    alias partAlias1 for part1;
}
package Q {
    alias PartDefAlias2 for PartDef1;
    alias partAlias2 for part1;
}
part def PartDef1;
abstract part part1 : PartDef1;
package R {
    part def PartDef3;
    alias PartDefAlias3 for R::PartDef3;
}
