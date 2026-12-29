// rows: construct:members-end-reference, construct:features-end-reference, compartment:features-compartment, compartment:members-compartment
// follows: an `end` usage without element keyword is written with `ref`, with a name or without
part def T;
part def Members {
    part a : T;
    end ref x : T;
    end ref : T;
    end ref :> a;
    end ref [2];
    end ref y = 3;
}
part def Features {
    a : T;
    end ref : T;
    end ref :> a;
    end ref ::> a;
    end ref [2];
    end ref ordered;
}
package P {
    end ref z : T;
}
