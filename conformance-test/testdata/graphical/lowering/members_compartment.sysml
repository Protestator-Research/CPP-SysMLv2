// rows: compartment:members-compartment
// follows: Table 3, row 'Package with members compartment'
package Package1 {
    part def PartDef1;
    part def PartDef2;
    part part1 : PartDef1;
    part part2 : PartDef2;
}
part def Holder {
    part def Inner;
    doc /* Members of a definition. */
    attribute x;
}
