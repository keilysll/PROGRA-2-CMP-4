#include "PedidoBebida.h"

PedidoBebida::PedidoBebida(int id, int cantidad):Pedido(id,cantidad)
{
	this->costo = 5;
}

PedidoBebida::~PedidoBebida()
{
}

string PedidoBebida::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"tipo\":\"bebida\",\"cantidad\":" << cantidad<< ",\"costo\":" << costo << "}";
	return ss.str();
}
