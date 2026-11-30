#include "Cupon.h"

Cupon::Cupon(int unidades)
{
	this->unidades = unidades;
}

Cupon::~Cupon()
{
}

int Cupon::getUnidades()
{
	return unidades;
}

void Cupon::setUnidades(int unidades)
{
	this->unidades = unidades;
}

string Cupon::toJsonPtr(Cupon* c)
{
	return c->toJson();
}
