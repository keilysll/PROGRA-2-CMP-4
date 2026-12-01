#include "Credito.h"

Credito::Credito(int deudaCuotaFija)
{
	this->deudaCuotaFija = deudaCuotaFija;
}

Credito::~Credito()
{
}

int Credito::getDeuda()
{
	return deudaCuotaFija;
}

void Credito::setDeuda(int deudaCuotaFija)
{
	this->deudaCuotaFija = deudaCuotaFija;
}

string Credito::toJsonPtr(Credito* c)
{
	return c->toJson();
}
