#include "Centro.h"

Centro::Centro(string nombre)
{
	this->nombre = nombre;
}

Centro::~Centro()
{
}

string Centro::getNombre()
{
	return nombre;
}

string Centro::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"usuarios\":" << usuarios.toJson() << "}";
	return ss.str();
}

void Centro::operator+=(Usuario* u)
{
	usuarios.agregar(u);
}

void Centro::reservar(string nombre, int id, string sala, int capac)
{
	Usuario* u = usuarios.buscar(nombre);
	u->reservar(id, sala, capac);
}

void Centro::cancelar(string nombre, int id)
{
	Usuario* u = usuarios.buscar(nombre);
	u->cancelar(id);
}

int Centro::totalFacturado()
{
	int total = 0;
	for (int i = 0; i < usuarios.size(); i++)
	{
		total = total + usuarios.obtener(i)->totalFacturado();
	}
	return total;
}

int Centro::reservasPremium()
{
	int total = 0;
	for (int i = 0; i < usuarios.size(); i++)
	{
		total = total + usuarios.obtener(i)->reservasPremium();
	}
	return total;
}

int Centro::personasReservadas()
{
	int total = 0;
	for (int i = 0; i < usuarios.size(); i++)
	{
		total = total + usuarios.obtener(i)->personasReservadas();
	}
	return total;
}
