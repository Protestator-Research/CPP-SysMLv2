// rows: construct:repeated-relationship, construct:specialization-append-usage, edge:subclassification, edge:definition, edge:binary-dependency, edge:n-ary-dependency-client-link, edge:n-ary-dependency-supplier-link, edge:import, edge:annotation-link
// follows: a relationship stated twice is written once, at its first occurrence; different edges of one kind are all written
part def A;
part def B :> A;
part x : B : A;
package P1;
package P2;
package P3 {
    private import P1 {
        /* On the repeated import. */
    }
}
dependency P1 to P2 {
    /* On the repeated dependency. */
}
dependency P2, P1 to P3;
comment N about A /* Twice. */
