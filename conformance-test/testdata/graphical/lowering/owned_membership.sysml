// rows: edge:owned-membership, construct:ownership-overrides-nesting, construct:owned-usage-becomes-feature
// follows: Table 3, row 'Membership (owned member)'; the edge wins over the nesting
package Package0 {
    package Package1;
    part def Moved;
}
package Outer;
part def Holder {
    ref part wheel : Holder;
}
