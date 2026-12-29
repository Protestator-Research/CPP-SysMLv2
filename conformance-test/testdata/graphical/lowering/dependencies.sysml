// rows: edge:binary-dependency
// follows: Table 1, row 'Dependency'; without a name the textual parser needs `from` to be left out
package Package1;
package Package2;
dependency Package2 to Package1;
dependency <u> Use from Package1 to Package2;
package Package3 {
    part def X;
    part def Y;
    dependency uses from Package3::X to Package3::Y;
}
dependency Package3::X to Package1;
