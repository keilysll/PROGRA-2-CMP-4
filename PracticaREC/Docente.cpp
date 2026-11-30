#include "Docente.h"

Docente::Docente(string id, string nombre):Usuario(id,nombre)
{
}

Docente::~Docente()
{
}

string Docente::toJson()
{
	stringstream ss;
	ss << "";
	return ss.str();
}
