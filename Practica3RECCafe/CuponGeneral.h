#pragma once
#include "Cupon.h"
class CuponGeneral :
    public Cupon
{
public:
    CuponGeneral(int unidades);
    ~CuponGeneral();
    string toJson();
};

