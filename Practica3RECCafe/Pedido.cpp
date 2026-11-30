#include "Pedido.h"

Pedido::Pedido(int id, int cantidad)
{
	this->id = id;
	this->cantidad = cantidad;
	this->costo = 0;
}

Pedido::~Pedido()
{
}

int Pedido::getId()
{
	return id;
}

int Pedido::getCantidad()
{
	return cantidad;
}

int Pedido::getCosto()
{
	return costo;
}



string Pedido::toJsonPtr(Pedido* p)
{
	return p->toJson();
}

void Pedido::setCosto(int costo)
{
	this->costo = costo;
}
