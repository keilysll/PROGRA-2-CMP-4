#include "SalaPremium.h"

SalaPremium::SalaPremium(string codigo, int capacidad):Sala(codigo,capacidad)
{
}

SalaPremium::~SalaPremium()
{
}

string SalaPremium::toJson()
{
	stringstream ss;
	ss << "{\"codigo\":\"" << codigo << "\",\"tipo\":\"premium\",\"capacidad\":" << capacidad << "}";
	return ss.str();
}

int SalaPremium::costo(int cantidad)
{
	return cantidad*10;
}
