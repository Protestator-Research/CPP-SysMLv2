package VehicleModel {
    abstract part def Vehicle {
        attribute mass : ScalarValues::Real;
    }
    part def Car :> VehicleModel::Vehicle {
        part engine : Engine [1];
    }
    part def Engine;
}
