#include "Estudiante.h"

Estudiante::Estudiante(string id, string nombre):Usuario(id,nombre)
{
}

Estudiante::Estudiante(string id) :Usuario(id," ")
{

}

Estudiante::~Estudiante()
{
}

string Estudiante::toJson()
{
	stringstream ss;
	ss << "";
	return ss.str();
}
