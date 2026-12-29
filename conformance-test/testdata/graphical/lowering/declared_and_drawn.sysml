// rows: construct:specialization-declared-and-drawn, edge:subclassification, edge:definition, edge:subsetting, relationship:defined by
// follows: a declaration is copied verbatim; the same relationship drawn or listed again is written a second time
part def A;
part def B :> A, A;
part x : B : B;
part a;
part y :> a :> a;
part z : B : B;
