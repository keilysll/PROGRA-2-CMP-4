#include "Cafeteria.h"

Cafeteria::Cafeteria(string nombre)
{
	this->nombre = nombre;
}

Cafeteria::~Cafeteria()
{
}

void Cafeteria::operator+=(Cliente* c)
{
	if (clientes.buscar(c) != NULL)
		throw exception(("cliente " + c->getNombre() + " ya registrado").c_str());
	clientes.registrar(c);
}

void Cafeteria::registrarCupon(string nombre, Cupon* c)
{
	Cliente* cl = clientes.buscar(new Cliente(nombre));
	if (cl == NULL)
		throw exception(("cliente " + nombre + " no encontrado").c_str());
	cl->registrarCupon(c);
}

void Cafeteria::comprar(string nombre, Pedido* p)
{
	Cliente* cl = clientes.buscar(new Cliente(nombre));
	if (cl == NULL)
		throw exception(("cliente " + nombre + " no encontrado").c_str());
	cl->comprar(p);
}

string Cafeteria::toJson()
{
	clientes.ordenar(Cliente::ordenarNombreAsc);
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"clientes\":"<<clientes.toJson(Cliente::toJsonPtr)<<"}";
	return ss.str();
}

int Cafeteria::totalFacturado()
{
	int total = 0;
	for (int i = 0; i < clientes.getTam(); i++)
	{
		total = total + clientes[i]->totalFacturado();
	}
	return total;
}

int Cafeteria::cantidadPedidosComida()
{
	int cont = 0;
	for (int i = 0; i < clientes.getTam(); i++)
	{
		cont = cont + clientes[i]->cantidadPedidosComida();
	}
	return cont;
}

string Cafeteria::clienteMayorConsumo()
{
	Cliente* mayor = clientes[0];
	for (int i = 0; i < clientes.getTam(); i++)
	{
		Cliente* c = clientes[i];
		if (c->totalUnidades() > mayor->totalUnidades() || (c->totalUnidades() == mayor->totalUnidades() && c->getNombre() < mayor->getNombre()))
			mayor = c;

	}
	return mayor->getNombre();
}
