#pragma once
#include "Paquete.h"
class PaqueteFragil :
    public Paquete
{
public:
    PaqueteFragil(int id,int kg);
    ~PaqueteFragil();
    string toJson();

};

