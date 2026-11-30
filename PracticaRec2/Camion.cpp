#include "Camion.h"

Camion::Camion(string placa, int capacMax):Vehiculo(placa,capacMax)
{
	this->capacMax = 5000;
}

Camion::~Camion()
{
}

bool Camion::acepta(Paquete* p)
{
	return dynamic_cast<PaqueteEstandar*>(p) != NULL || dynamic_cast<PaqueteFragil*>(p) != NULL;
}

string Camion::tipo()
{
	return "camion";
}

string Camion::toJson()
{
	stringstream ss;
	ss << "{\"placa\":\"" << placa << "\",\"tipo\":\"" << tipo() << "\",\"capacidadMaxima\":" << capacMax << ",\"pesoActual\":" << pesoAct << "}";
	return ss.str();
}
