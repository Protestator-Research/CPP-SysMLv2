// rows: construct:annotation-effective-owner, construct:qualified-end-name, node:documentation-node, edge:annotation-link, edge:binary-dependency
// follows: a documentation node nested in P documents a, so its qualified name is a::D, not P::D
part a {
    doc D /* About a. */
}
package P;
part b;
dependency b to a::D;
