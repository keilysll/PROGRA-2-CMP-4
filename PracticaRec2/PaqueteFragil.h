#pragma once
#include "Paquete.h"
class PaqueteFragil :
    public Paquete
{
public:
    PaqueteFragil(int id, int peso, string destino);
    ~PaqueteFragil();
    int costoExtra();
    string toJson();
    string tipo();
};

