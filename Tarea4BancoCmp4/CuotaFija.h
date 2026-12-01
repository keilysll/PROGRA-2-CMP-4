#pragma once
#include "Pago.h"
class CuotaFija :
    public Pago
{
private:
    int montoFijo;
public:
    CuotaFija(int id, int fecha);
    ~CuotaFija();
    int getmontoFijo();
    string toJson();
};

