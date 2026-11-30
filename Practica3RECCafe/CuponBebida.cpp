#include "CuponBebida.h"

CuponBebida::CuponBebida(int unidades):Cupon(unidades)
{
}

CuponBebida::~CuponBebida()
{
}

string CuponBebida::toJson()
{
	stringstream ss;
	ss << "{\"tipo\":\"bebida\",\"unidades\":"<<unidades<<"}";
	return ss.str();
}
