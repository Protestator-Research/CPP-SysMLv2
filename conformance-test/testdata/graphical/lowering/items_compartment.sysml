// rows: compartment:items-compartment
// follows: Table 8, row 'Items Compartment'
item def T;
item def Base {
    item item3;
    item item5;
    item item8 : T;
}
item def Holder :> Base {
    item item1 : T [1..*] ordered nonunique;
    item item3R : T redefines item3;
    item :>> item5;
    item item8R = item8;
    ref item item9 : T;
    item item10;
}
