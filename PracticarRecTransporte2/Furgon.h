#pragma once
#include "Vehiculo.h"
class Furgon :
    public Vehiculo
{
public:
    Furgon(string placa);
    ~Furgon();
    string toJson();
    bool admiteFragiles();

};

