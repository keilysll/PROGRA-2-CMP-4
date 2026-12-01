#include "Sala.h"

Sala::Sala(string codigo, int capacidad)
{
	this->codigo = codigo;
	this->capacidad = capacidad;
}

Sala::~Sala()
{
}

string Sala::getClave()
{
	return codigo;
}

int Sala::getCapac()
{
	return capacidad;
}
