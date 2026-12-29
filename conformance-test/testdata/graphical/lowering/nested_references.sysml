// rows: node:part-ref, node:item-ref, construct:ref-already-written
// follows: Tables 8 and 9, usage rows; a referential usage nested in a definition stays referential
item def I;
part def P;
part def Holder {
    ref part wheel : P;
    ref item load : I;
}
