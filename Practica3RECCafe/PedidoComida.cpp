#include "PedidoComida.h"

PedidoComida::PedidoComida(int id, int cantidad):Pedido(id,cantidad)
{
	this->costo = 12;
}

PedidoComida::~PedidoComida()
{
}

string PedidoComida::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"tipo\":\"comida\",\"cantidad\":" << cantidad<< ",\"costo\":" << costo << "}";
	return ss.str();
}
