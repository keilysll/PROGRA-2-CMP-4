#include "Vehiculo.h"

Vehiculo::Vehiculo(string placa, int capacMax)
{
	this->placa = placa;
	this->capacMax = capacMax;
	this->pesoAct = 0;
}

Vehiculo::~Vehiculo()
{
}

string Vehiculo::getPlaca()
{
	return placa;
}

int Vehiculo::getCapacMax()
{
	return capacMax;
}

int Vehiculo::getPesoAct()
{
	return pesoAct;
}

string Vehiculo::toJsonPtr(Vehiculo* v)
{
	return v->toJson();
}


bool Vehiculo::operator==(Vehiculo& otro)
{
	return placa == otro.placa;
}

bool Vehiculo::operator==(Vehiculo* v)
{
	return v->placa == placa;
}

void Vehiculo::registrarPaquete(Paquete* p)
{
	paquetes.registrar(p);
}

int Vehiculo::pesoActual(int PesoPaq)
{
	return pesoAct = pesoAct + PesoPaq;
}


