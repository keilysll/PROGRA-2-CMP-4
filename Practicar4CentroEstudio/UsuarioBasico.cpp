#include "UsuarioBasico.h"

UsuarioBasico::UsuarioBasico(string nombre, int saldo):Usuario(nombre,saldo)
{
}

UsuarioBasico::~UsuarioBasico()
{
}

string UsuarioBasico::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"tipo\":\"basico\",\"saldo\":" << saldo << ",\"reservas\":"<<reservas.toJson()<<"}";
	return ss.str();
}

bool UsuarioBasico::puedePremium()
{
	return false;
}

int UsuarioBasico::calcularCosto(Sala* sala, int personas)
{
	return sala->costo(personas);
}
