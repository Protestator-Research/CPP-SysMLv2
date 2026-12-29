// rows: construct:subsetting-shorthand-reference, compartment:features-compartment, compartment:members-compartment
// follows: `x :> a` without prefix is also the KerML relationship `subsetting x :> a` in a body; `ref` keeps it a usage
part def D {
    a : D;
    ref x :> a;
    ref y subsets a [2];
    ref 'z z' :> a ordered;
    v : D :> a;
    part b;
    ref u :> b;
    ref w subsets b [0..*];
    ref s :> b { doc /* d */ }
}
part p {
    c : D;
    ref e :> c;
    part f;
    ref g :> f;
}
package P {
    part h;
    i :> h;
}
