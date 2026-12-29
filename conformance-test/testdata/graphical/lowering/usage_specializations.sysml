// rows: edge:definition, edge:subsetting, edge:redefinition, edge:reference-subsetting, construct:specialization-append-usage, construct:unnamed-with-textual-form
// follows: Table 4, rows 'Part defined by Part Definition', 'Subsetting', 'Redefinition'; Table 9 (reference-subsetting)
part def Part1;
part def Part1S :> Part1;
part part1 : Part1 [0..*] {
    part part2 : Part1 [0..*];
}
part part1S [1] : Part1S :> part1 {
    part part2R : Part1S :>> part1::part2;
}
part action1 ::> part1;
part : Part1;
