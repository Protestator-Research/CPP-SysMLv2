// rows: construct:qualified-end-name, edge:subclassification, edge:definition
// follows: ends in different namespaces are written as qualified names from the root
package VehicleModel {
    abstract part def Vehicle;
    part def Car :> VehicleModel::Vehicle {
        part engine [1] : VehicleModel::'V8 Engine';
    }
    part def 'V8 Engine';
}
package Use {
    part spare : VehicleModel::'V8 Engine';
}
package Lib {
    part def Base;
}
part def Sub :> Lib::Base {
    part Lib;
}
part q : Lib::Base {
    part Lib;
}
