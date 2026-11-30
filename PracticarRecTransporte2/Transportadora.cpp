#include "Transportadora.h"

Transportadora::Transportadora(string nombre)
{
	this->nombre = nombre;
}

Transportadora::~Transportadora()
{
}

string Transportadora::getNombre()
{
	return nombre;
}

string Transportadora::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"vehiculos\":"<<vehiculos.toJson(Vehiculo::toJsonPtr)<<"}";
	return ss.str();
}

void Transportadora::operator+=(Vehiculo* v)
{
	if (vehiculos.buscar(v) != NULL)
		throw exception(("vehiculo "+ v->getPlaca() + " ya registrado").c_str());
	vehiculos.registrar(v);
}

void Transportadora::cargar(string placa, Paquete* p)
{
	Vehiculo* v = vehiculos.buscar(new Camion(placa));
	if (v == NULL)
		throw exception(("vehiculo " +placa + " no encontrado").c_str());
	v->cargar(p);
}

int Transportadora::totalKg()
{
	int total = 0;
	for (int i = 0; i < vehiculos.getTam(); i++)
	{
		total = total + vehiculos[i]->totalKg();
	}
	return total;
}

int Transportadora::cantidadFragiles()
{
	int cont = 0;
	for (int i = 0; i < vehiculos.getTam(); i++)
	{
		cont = cont + vehiculos[i]->cantidadFragiles();
	}
	return cont;
}

int Transportadora::valorCarga()
{
	int total = 0;
	for (int i = 0; i < vehiculos.getTam(); i++)
	{
		total = total + vehiculos[i]->valorCarga();
	}
	return total;
}
