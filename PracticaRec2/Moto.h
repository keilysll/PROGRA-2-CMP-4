#pragma once
#include "Vehiculo.h"
class Moto :
    public Vehiculo
{
public:
    Moto(string placa, int capacMax);
    Moto(string placa);
    ~Moto();
    bool acepta(Paquete* p);
    string tipo();
    string toJson();

};

