#include "Furgon.h"

Furgon::Furgon(string placa):Vehiculo(placa)
{
	this->capacidad = 20;
}

Furgon::~Furgon()
{
}

string Furgon::toJson()
{
	stringstream ss;
	ss << "{\"placa\":\""<<placa<<"\",\"tipo\":\"furgon\",\"disponible\":" << capacidad << ",\"paquetes\":"<<paquetes.toJson(Paquete::toJsonPtr)<<"}";
	return ss.str();
}

bool Furgon::admiteFragiles()
{
	return false;
}
