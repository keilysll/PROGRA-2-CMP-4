#include "Revista.h"

Revista::Revista(string codigo, string titulo, int edicion):Material(codigo,titulo)
{
	this->edicion = edicion;
}

Revista::~Revista()
{
}

int Revista::getEdicion()
{
	return edicion;
}

string Revista::toJson()
{
	stringstream ss;
	ss << "{\"codigo\":\""<<codigo<<"\",\"titulo\":\"" << titulo << "\",\"tipo\":\"revista\",\"edicion\":" << edicion << "}";
	return ss.str();
}

int Revista::LimiteMax()
{
	return 2;
}

