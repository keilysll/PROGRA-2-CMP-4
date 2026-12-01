#pragma once
#include "Credito.h"
class CreditoCuotaFija :
    public Credito
{
public:
    CreditoCuotaFija(int deudaCuotaFija);
    ~CreditoCuotaFija();
    string toJson();
};

