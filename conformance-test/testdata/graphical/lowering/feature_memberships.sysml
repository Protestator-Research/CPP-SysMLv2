// rows: edge:composite-feature-membership, edge:noncomposite-feature-membership, construct:ref-already-written
// follows: Table 4, rows 'Feature Membership (isComposite=true / false)'
part def Part1;
part def Part2;
part def PartDef1 {
    part part2 : Part2 [0..*];
}
part part1 : Part1 [0..1] {
    ref part part3 : Part2 [0..*];
    ref part part4 : Part2;
    abstract ref part part5 : Part2;
}
