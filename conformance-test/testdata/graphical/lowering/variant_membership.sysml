// rows: construct:variant-by-ownership, edge:owned-membership
// follows: Table 4, row 'Variant Membership' (`«variant part»` cannot be written in the format)
part def Part1;
variation part part1 : Part1 {
    variant part part1a : Part1;
    variant part part1b : Part1;
}
