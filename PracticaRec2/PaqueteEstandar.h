#pragma once
#include "Paquete.h"
class PaqueteEstandar :
    public Paquete
{
public:
    PaqueteEstandar(int id, int peso, string destino);
    PaqueteEstandar(int id);
    ~PaqueteEstandar();
    int costoExtra();
    string toJson();
    string tipo();
};

