#pragma once
#include "Vehiculo.h"
class Furgoneta :
    public Vehiculo
{
public:
    Furgoneta(string placa, int capacMax);
    ~Furgoneta();
    bool acepta(Paquete* p);
    string tipo();
    string toJson();
};

