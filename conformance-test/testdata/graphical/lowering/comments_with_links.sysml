// rows: edge:annotation-link, annotation:comment, node:comment-without-keyword, node:comment-with-keyword
// follows: Table 2, row 'Annotation'; an unnamed comment with one link is written in the body of the annotated element
item A {
    /* Unnamed, one link. */
}
part B {
    locale "en" /* Unnamed with locale. */
}
package P {
    comment Comment1 about A /* One link. */
    comment Comment2 about A, B /* Two links. */
}
comment Comment3 about P::Comment1 /* About a comment. */
