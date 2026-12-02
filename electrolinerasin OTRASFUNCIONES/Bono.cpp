#include "Bono.h"

Bono::Bono(int kwh)
{
	this->kwh = kwh;
}

Bono::~Bono()
{
}

int Bono::getKwh()
{
	return kwh;
}

void Bono::setKwh(int kwh)
{
	this->kwh = kwh;
}

string Bono::toJsonPtr(Bono* b)
{
	return b->toJson();
}

void Bono::usar(int cantidad)
{
	kwh = kwh - cantidad;
}
