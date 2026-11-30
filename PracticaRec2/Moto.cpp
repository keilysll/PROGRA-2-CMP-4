#include "Moto.h"

Moto::Moto(string placa, int capacMax):Vehiculo(placa,capacMax)
{
	this->capacMax = 50;
}

Moto::Moto(string placa) :Vehiculo(placa,0)
{
}

Moto::~Moto()
{
}

bool Moto::acepta(Paquete* p)
{
	return dynamic_cast<PaqueteEstandar*>(p) != NULL;
}

string Moto::tipo()
{
	return "moto";
}

string Moto::toJson()
{
	stringstream ss;
	ss << "{\"placa\":\""<<placa<<"\",\"tipo\":\""<<tipo()<<"\",\"capacidadMaxima\":" << capacMax << ",\"pesoActual\":" << pesoAct << "}";
	return ss.str();
}
