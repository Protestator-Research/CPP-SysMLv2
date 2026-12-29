// rows: construct:alias-unqualified, construct:qualified-end-name, compartment:attributes-compartment, compartment:parts-compartment, compartment:general-compartment, compartment:documentation-compartment, edge:binary-dependency, edge:annotation-link
// follows: members of every kind are ordered by the source position of the construct that produces them; several aliases are written in the written order
package P {
    /* First. */
    part def A {
        attribute x;
        part b : A {
            doc /* About b. */
        }
        part c;
    }
    dependency P::A to P::A::b;
    part def Z;
    alias Y for P::Z;
    alias X for P::Z;
    doc /* About P. */
}
