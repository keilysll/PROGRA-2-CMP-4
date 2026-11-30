#pragma once
#include "Cupon.h"
class CuponBebida :
    public Cupon
{
public:
    CuponBebida(int unidades);
    ~CuponBebida();
    string toJson();
};

