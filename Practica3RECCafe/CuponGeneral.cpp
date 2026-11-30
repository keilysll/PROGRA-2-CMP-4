#include "CuponGeneral.h"

CuponGeneral::CuponGeneral(int unidades):Cupon(unidades)
{
}

CuponGeneral::~CuponGeneral()
{
}

string CuponGeneral::toJson()
{
	stringstream ss;
	ss << "{\"tipo\":\"general\",\"unidades\":"<<unidades<<"}";
	return ss.str();
}
