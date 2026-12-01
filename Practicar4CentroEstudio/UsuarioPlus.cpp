#include "UsuarioPlus.h"

UsuarioPlus::UsuarioPlus(string nombre, int saldo):Usuario(nombre,saldo)
{
}

UsuarioPlus::~UsuarioPlus()
{
}

string UsuarioPlus::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"tipo\":\"plus\",\"saldo\":" << saldo << ",\"reservas\":"<<reservas.toJson()<<"}";
	return ss.str();
}

bool UsuarioPlus::puedePremium()
{
	return true;
}

int UsuarioPlus::calcularCosto(Sala* sala, int personas)
{
	return sala->costo(personas) * 80/100;
}
