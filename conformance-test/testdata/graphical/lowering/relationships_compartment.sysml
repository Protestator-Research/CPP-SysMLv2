// rows: compartment:relationships-compartment, relationship:defined by, relationship:specializes, relationship:subsets, construct:repeated-relationship
// follows: Table 4, row 'Relationships Compartment' (the forward names only)
part def PartDef1;
part def PartDef2 :> PartDef1;
part part1 : PartDef1;
part part2 : PartDef2 :> part1;
