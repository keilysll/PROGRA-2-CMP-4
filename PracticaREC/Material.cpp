#include "Material.h"

Material::Material(string codigo, string titulo)
{
	this->codigo = codigo;
	this->titulo = titulo;
	this->estado = true;
}

Material::~Material()
{
}

string Material::getCodigo()
{
	return codigo;
}

string Material::getTitulo()
{
	return titulo;
}

string Material::toJsonPtr(Material* m)
{
	return m->toJson();
}

bool Material::operator==(Material* m)
{
	return m->codigo == codigo;
}

bool Material::getEstado()
{
	return estado;
}

void Material::setEstado(bool estado)
{
	this->estado = estado;
}
