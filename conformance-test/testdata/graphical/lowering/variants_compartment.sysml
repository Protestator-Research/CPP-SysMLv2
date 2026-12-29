// rows: compartment:variants-compartment, compartment:variant-elementusages-compartment
// follows: Table 4, rows 'Variants Compartment' and 'Variant Parts Compartment'
item def ItemDef;
part def Part1;
part part1 : Part1;
item item1 : ItemDef;
variation item itemChoice : ItemDef {
    variant part1;
    variant item references item1;
    variant part part2 : Part1;
    variant derived part part3 : Part1;
}
part def PartDef;
part def PartDef1 :> PartDef;
variation part partChoice : PartDef {
    variant part part1a : PartDef1;
    variant ref part part1b : PartDef1;
}
