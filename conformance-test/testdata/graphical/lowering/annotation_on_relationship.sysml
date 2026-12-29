// rows: construct:annotation-on-relationship, edge:annotation-link, edge:binary-dependency, edge:import
// follows: textual notation 7.3.2 (dependency body) and 7.5.3 (import body)
package Package1 {
    private import Package2 {
        /* About the import. */
    }
}
package Package2;
dependency dep from Package1 to Package2 {
    doc /* About the dependency. */
}
dependency Package2 to Package1 {
    comment Note /* About the other dependency. */
}
