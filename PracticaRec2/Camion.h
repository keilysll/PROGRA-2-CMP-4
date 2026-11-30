#pragma once
#include "Vehiculo.h"
class Camion :
    public Vehiculo
{
public:
    Camion(string placa, int capacMax);
    ~Camion();
    bool acepta(Paquete* p);
    string tipo();
    string toJson();
};

