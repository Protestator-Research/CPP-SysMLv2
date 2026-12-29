// rows: node:n-ary-association-dot, edge:n-ary-dependency-client-link, edge:n-ary-dependency-supplier-link
// follows: Table 1, row 'Dependency - nary'
package Package1;
package Package2;
package Package3;
package Package4;
dependency Package1, Package2 to Package3, Package4;
dependency Use from Package1 to Package3, Package4;
