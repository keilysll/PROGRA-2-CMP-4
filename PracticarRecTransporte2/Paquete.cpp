#include "Paquete.h"

Paquete::Paquete(int id, int kg)
{
	this->id = id;
	this->kg = kg;
	this->costo = costo;
}

Paquete::~Paquete()
{
}

int Paquete::getId()
{
	return id;
}

int Paquete::getKg()
{
	return kg;
}

int Paquete::getCosto()
{
	return costo;
}

string Paquete::toJsonPtr(Paquete* p)
{
	return p->toJson();
}

bool Paquete::operator==(Paquete* p)
{
	return p->id == id;
}

bool Paquete::operator==(Paquete& p)
{
	return p.id == id;
}

