#include "Reserva.h"

Reserva::Reserva(int id, Sala* sala, int personas, int costo)
{
	this->id = id;
	this->sala = sala;
	this->personas = personas;
	this->costo = costo;
}

Reserva::Reserva(int id)
{
	this->id = id;
}

Reserva::~Reserva()
{
}

string Reserva::getClave()
{
	return to_string(id);
}

int Reserva::getId()
{
	return id;
}

Sala* Reserva::getSala()
{
	return sala;
}

int Reserva::getPersonas()
{
	return personas;
}

int Reserva::getCosto()
{
	return costo;
}

string Reserva::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"sala\":\"" << sala->getClave() << "\",\"personas\":" << personas << ",\"costo\":" << costo << "}";
	return ss.str();
}

bool Reserva::operator==(Reserva* r)
{
	return r->id == id;
}

bool Reserva::operator==(Reserva& r)
{
	return r.id == id;
}

