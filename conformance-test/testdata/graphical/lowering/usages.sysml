// rows: node:attribute, node:enumeration, node:item, node:item-ref, node:part, node:part-ref, construct:ref-already-written
// follows: Tables 5, 8, 9, usage rows; Table 4, row 'Name Compartment - Usage'
attribute def A1;
enum def E1;
item def I1;
part def P1;
attribute attribute1 : A1;
enum enum1 : E1;
item item1 : I1;
ref item item2 : I1;
part <'p#2'> part1 : P1;
ref part part2 : P1;
ref part part3 : P1;
abstract ref individual part part4 : P1;
