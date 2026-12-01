
#include "SalaNormal.h"

SalaNormal::SalaNormal(string codigo, int capacidad):Sala(codigo,capacidad)
{
}

SalaNormal::~SalaNormal()
{
}

string SalaNormal::toJson()
{
	stringstream ss;
	ss << "{\"codigo\":\""<<codigo<<"\",\"tipo\":\"normal\",\"capacidad\":" << capacidad << "}";
	return ss.str();
}

int SalaNormal::costo(int cantidad)
{
	return cantidad * 5;
}
