#include "Paquete.h"

Paquete::Paquete(int id, int peso, string destino)
{
	this->id = id;
	this->peso = peso;
	this->destino = destino;
}

Paquete::~Paquete()
{
}

int Paquete::getId()
{
	return id;
}

int Paquete::getPeso()
{
	return peso;
}

string Paquete::getDestino()
{
	return destino;
}

string Paquete::toJsonPtr(Paquete* p)
{
	return p->toJson();
}



bool Paquete::operator==(Paquete& otro)
{
	return id == otro.id;
}

bool Paquete::operator==(Paquete* p)
{
	return p->id == id;
}

