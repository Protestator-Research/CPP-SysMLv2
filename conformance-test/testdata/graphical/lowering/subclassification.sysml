// rows: edge:subclassification, construct:specialization-append-definition
// follows: Table 4, row 'Subclassification'
part def Part2;
part def Part2S :> Part2;
part def Other;
part def Part2T :> Other, Part2;
part def Both :> Part2, Other;
