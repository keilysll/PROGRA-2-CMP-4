#pragma once
#include "Credito.h"
class CreditoCuotaVariable :
    public Credito
{
public:
    CreditoCuotaVariable(int deudaCuotaFija);
    ~CreditoCuotaVariable();
    string toJson();
};

