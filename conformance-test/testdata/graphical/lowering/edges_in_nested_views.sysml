// rows: edge:subclassification, edge:binary-dependency, edge:owned-membership, edge:import, construct:ownership-overrides-nesting
// follows: where an edge is written decides the namespace of a dependency only; specialization, membership and import edges do not depend on it
part def T :> P::S::U;
package Q {
    private import P;
}
package P {
    part def S {
        part def U;
    }
    dependency T to P::S::U;
}
