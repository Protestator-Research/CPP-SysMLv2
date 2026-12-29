// rows: node:documentation-node, annotation:documentation, edge:annotation-link
// follows: Table 2, rows 'Documentation' and 'Annotation-Documentation'
part def Part1 {
    doc locale "fr_BE" /* Ceci n'est pas une pipe. */
}
part part1 : Part1 {
    attribute a;
    doc /* documentation-text */
    doc Document1 /* This is documentation. */
}
