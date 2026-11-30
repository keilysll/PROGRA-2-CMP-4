#pragma once
#include "Paquete.h"
class PaqueteRefrigerado :
    public Paquete
{
public:
    PaqueteRefrigerado(int id, int peso, string destino);
    ~PaqueteRefrigerado();
    int costoExtra();
    string toJson();
    string tipo();
};

