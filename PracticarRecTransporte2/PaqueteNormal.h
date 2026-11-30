#pragma once
#include "Paquete.h"
class PaqueteNormal :
    public Paquete
{
public:
    PaqueteNormal(int id, int kg);
    PaqueteNormal(int id);
    ~PaqueteNormal();
    string toJson();
};

