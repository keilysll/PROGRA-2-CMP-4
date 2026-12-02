#include "Red.h"

Red::Red(string nombre)
{
	this->nombre = nombre;
}

Red::~Red()
{
}

void Red::operator+=(Cliente* c)
{
	if (clientes.buscar(c) != NULL)
		throw exception(("el cliente "+c->getNombre() + " ya esta registrado").c_str());
	clientes.registrar(c);
}

void Red::registrarBono(string nombre, Bono* b)
{
	Cliente* c = clientes.buscar(new Cliente(nombre));
	if (c == NULL)
		throw exception(("cliente " +nombre +" no encontrado").c_str());
	c->registrarBono(b);
}

void Red::registrarCarga(string nombre, Carga* c)
{
	Cliente* cl = clientes.buscar(new Cliente(nombre));
	if (cl == NULL)
		throw exception(("cliente " + nombre + " no encontrado").c_str());
	cl->cargar(c);
}

string Red::toJson()
{
	clientes.ordenar(Cliente::ordenarNombre);
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"clientes\":"<<clientes.toJson(Cliente::toJsonPtr)<<"}";
	return ss.str();
}

int Red::totalFacturado()
{
	int total = 0;
	for (int i = 0; i < clientes.getTam(); i++)
	{
		total = total + clientes[i]->totalFacturado();
	}
	return total;
}

string Red::clienteMayorConsumo()
{
	Cliente* mayor = clientes[0];
	for (int i = 0; i < clientes.getTam(); i++)
	{
		Cliente* c = clientes[i];
		if (mayor->totalKWH() < c->totalFacturado())
		{
			mayor = c;
		}
	}
	return mayor->getNombre();
}

int Red::cantidadCargasRapidas()
{
	int cont = 0;
	for (int i = 0; i < clientes.getTam(); i++)
	{
		cont = cont + clientes[i]->cantidadCargasRapidas();
	}
	return cont;
}
