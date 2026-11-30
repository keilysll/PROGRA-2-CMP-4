#include "Usuario.h"

Usuario::Usuario(string id, string nombre)
{
	this->id = id;
	this->nombre = nombre;
}

Usuario::~Usuario()
{
}

string Usuario::getId()
{
	return id;
}

string Usuario::getNombre()
{
	return nombre;
}

bool Usuario::operator==(Usuario* u)
{
	return id == u->id;
}

Lista<Material>* Usuario::getMateriales()
{
	return &materiales;
}

void Usuario::registrarPrestamoMaterial(Material* m)
{
	if(tamPrestamos() < 3)
	{
		materiales.registrar(m);
	}
	else
	{
		throw exception(("el usuario " + id + "alcanzo su limite de prestamos").c_str());
	}
	
}

int Usuario::tamPrestamos()
{
	return materiales.getTam();
}
