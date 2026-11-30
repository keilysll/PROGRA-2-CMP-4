#include "PaqueteRefrigerado.h"

PaqueteRefrigerado::PaqueteRefrigerado(int id, int peso, string destino):Paquete(id,peso,destino)
{
}

PaqueteRefrigerado::~PaqueteRefrigerado()
{
}

int PaqueteRefrigerado::costoExtra()
{
	return 100;
}

string PaqueteRefrigerado::toJson()
{
	stringstream ss;
	ss << "{\"id\":" << id << ",\"peso\":" << peso << ",\"destino\":\"" << destino << "\",\"tipo\":\"" << tipo() << "\",\"costoExtra\":" << costoExtra() << "}";
	return ss.str();
}

string PaqueteRefrigerado::tipo()
{
	return "refrigerado";
}
