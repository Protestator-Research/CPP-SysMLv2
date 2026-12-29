// rows: compartment:directed-features-compartment, construct:directed-visibility, construct:derived-entry
// follows: graphical BNF directed-features-compartment (no table row)
part def T;
part def Holder {
    in part a : T;
    out attribute b;
    inout item c;
    private in part d : T;
    out derived attribute e;
}
