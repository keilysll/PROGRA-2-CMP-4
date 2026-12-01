#pragma once
#include "Sala.h"
class SalaPremium :
    public Sala
{
public:
	SalaPremium(string codigo, int capacidad);
	~SalaPremium();
	string toJson();
	int costo(int cantidad);
};
