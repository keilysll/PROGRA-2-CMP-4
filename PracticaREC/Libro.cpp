#include "Libro.h"

Libro::Libro(string codigo, string titulo, string autor):Material(codigo,titulo)
{
	this->autor = autor;
}

Libro::Libro(string codigo) :Material(codigo, " ")
{
	this->autor = autor;
}

Libro::~Libro()
{
}

string Libro::getAutor()
{
	return autor;
}

string Libro::toJson()
{
	stringstream ss;
	ss << "{\"codigo\":\"" << codigo << "\",\"titulo\":\"" << titulo << "\",\"tipo\":\"libro\",\"autor\":\""<<autor<<"\"}";
	return ss.str();
}

int Libro::LimiteMax()
{
	return 3;
}

void Libro::setEstado(bool estado)
{
	this->estado = estado;
}



