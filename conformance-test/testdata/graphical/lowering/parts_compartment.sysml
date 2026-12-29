// rows: compartment:parts-compartment, construct:derived-entry
// follows: Table 9, row 'Parts Compartment'; entries with a full usage prefix
part def T;
part def Holder {
    part part1 : T [1..*] ordered nonunique;
    in derived abstract constant ref part part2 : T;
    derived part part3 : T;
    in derived abstract part part4 : T;
    individual part part5 : T;
    part part6 : T [2];
    part : T;
}
