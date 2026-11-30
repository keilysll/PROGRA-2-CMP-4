#pragma once
#include "Vehiculo.h"
class Camion :
    public Vehiculo
{
public:
    Camion(string placa);
    ~Camion();
    string toJson();
};

