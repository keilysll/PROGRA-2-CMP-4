#include "Furgoneta.h"

Furgoneta::Furgoneta(string placa, int capacMax):Vehiculo(placa,capacMax)
{
	this->capacMax = 500;
}

Furgoneta::~Furgoneta()
{
}

bool Furgoneta::acepta(Paquete* p)
{
	return p != NULL;
}

string Furgoneta::tipo()
{
	return "furgoneta";
}

string Furgoneta::toJson()
{
	stringstream ss;
	ss << "{\"placa\":\"" << placa << "\",\"tipo\":\"" << tipo() << "\",\"capacidadMaxima\":" << capacMax << ",\"pesoActual\":" << pesoAct << "}";
	return ss.str();
}
