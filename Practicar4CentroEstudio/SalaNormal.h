#pragma once
#include "Sala.h"
class SalaNormal :
    public Sala
{
public:
	SalaNormal(string codigo, int capacidad);
	~SalaNormal();
	string toJson();
	int costo(int cantidad);
};
