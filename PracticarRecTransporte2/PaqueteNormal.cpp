#include "PaqueteNormal.h"

PaqueteNormal::PaqueteNormal(int id, int kg):Paquete(id,kg)
{
	this->costo = 2 * kg;
}

PaqueteNormal::PaqueteNormal(int id) :Paquete(id, 0)
{
}

PaqueteNormal::~PaqueteNormal()
{
}

string PaqueteNormal::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"tipo\":\"normal\",\"kg\":" << kg << ",\"costo\":" << costo << "}";
	return ss.str();
}
