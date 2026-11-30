#include "PaqueteFragil.h"

PaqueteFragil::PaqueteFragil(int id, int kg):Paquete(id,kg)
{
	this->costo = 4 * kg;
}

PaqueteFragil::~PaqueteFragil()
{
}

string PaqueteFragil::toJson()
{
	stringstream ss;
	ss << "{\"id\":" << id << ",\"tipo\":\"fragil\",\"kg\":" << kg << ",\"costo\":" << costo << "}";
	return ss.str();
}
