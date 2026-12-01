#include "CuotaFija.h"

CuotaFija::CuotaFija(int id, int fecha):Pago(id,fecha)
{

	this->montoFijo = 10;
}

CuotaFija::~CuotaFija()
{
}

int CuotaFija::getmontoFijo()
{
	return montoFijo;
}

string CuotaFija::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"fecha\":" << fecha << ",\"tipo\":\"cuota\"}";
	return ss.str();
}
