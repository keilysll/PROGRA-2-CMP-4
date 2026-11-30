#include "PaqueteFragil.h"

PaqueteFragil::PaqueteFragil(int id, int peso, string destino):Paquete(id,peso,destino)
{
}

PaqueteFragil::~PaqueteFragil()
{
}

int PaqueteFragil::costoExtra()
{
	return 50;
}

string PaqueteFragil::toJson()
{
	stringstream ss;
	ss << "{\"id\":" << id << ",\"peso\":" << peso << ",\"destino\":\"" << destino << "\",\"tipo\":\"" << tipo() << "\",\"costoExtra\":" << costoExtra() << "}";
	return ss.str();
}

string PaqueteFragil::tipo()
{
	return "fragil";
}
