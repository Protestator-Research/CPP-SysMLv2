// rows: node:package-with-name-inside, node:package-with-name-in-tab, compartment:general-compartment, construct:unnamed-with-textual-form
// follows: Table 3, rows 'Package (name in body)', 'Package (name in tab)', 'Package with owned members'
package Package1;
package <p3> Package3 {
    package Package4;
    part def Part2;
    part part2 : Part2;
}
package;
