// rows: compartment:attributes-compartment, construct:derived-entry, construct:inherited-entry
// follows: Table 5, row 'Attributes Compartment' (`readonly` is not in the textual notation)
attribute def T;
part def Base {
    attribute attribute2 : T;
    attribute attribute3 : T;
    attribute attribute5 : T;
    attribute attribute7 : T [*];
}
part def Derived :> Base {
    attribute attribute1 : T [1..*] ordered nonunique;
    attribute attribute3R : T redefines attribute3;
    attribute :>> attribute5;
    attribute attribute7S : T [1] :> attribute7;
    attribute attribute8 : T = attribute1;
    attribute attribute10 : T := attribute8;
    derived attribute attribute12;
    abstract attribute attribute14;
}
