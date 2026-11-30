#include "Camion.h"

Camion::Camion(string placa):Vehiculo(placa)
{
	this->capacidad = 50;
}

Camion::~Camion()
{
}

string Camion::toJson()
{
	stringstream ss;
	ss << "{\"placa\":\"" << placa << "\",\"tipo\":\"camion\",\"disponible\":" << capacidad << ",\"paquetes\":" << paquetes.toJson(Paquete::toJsonPtr) << "}";
	return ss.str();
}
