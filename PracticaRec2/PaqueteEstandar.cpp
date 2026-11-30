#include "PaqueteEstandar.h"

PaqueteEstandar::PaqueteEstandar(int id, int peso, string destino):Paquete(id,peso,destino)
{
}

PaqueteEstandar::PaqueteEstandar(int id) :Paquete(id,0 ," ")
{
}

PaqueteEstandar::~PaqueteEstandar()
{
}

int PaqueteEstandar::costoExtra()
{
	return 0;
}

string PaqueteEstandar::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"peso\":" << peso << ",\"destino\":\"" << destino<< "\",\"tipo\":\"" << tipo() << "\",\"costoExtra\":" << costoExtra() << "}";
	return ss.str();
}

string PaqueteEstandar::tipo()
{
	return "estandar";
}
