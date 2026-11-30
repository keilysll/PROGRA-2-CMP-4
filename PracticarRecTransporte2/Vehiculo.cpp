#include "Vehiculo.h"

Vehiculo::Vehiculo(string placa)
{
	this->placa = placa;
	this->capacidad = capacidad;
}

Vehiculo::~Vehiculo()
{
}

string Vehiculo::getPlaca()
{
	return placa;
}

int Vehiculo::getCapac()
{
	return capacidad;
}

void Vehiculo::setCapacidad(int capacidad)
{
	this->capacidad = capacidad;
}

void Vehiculo::cargar(Paquete* p)
{
	if (p->getKg() <= 0)
		throw exception(("peso invalido en paquete "+ to_string(p->getId())).c_str());

	
	if (paquetes.buscar(p) != NULL)
		throw exception(("paquete " + to_string(p->getId()) + " ya registrado").c_str());

	bool esFragil = dynamic_cast<PaqueteFragil*>(p) != NULL;
	if (esFragil && !admiteFragiles())
		throw exception(( placa +" no admite paquetes fragiles").c_str());
	
	if (p->getKg() > capacidad)
		throw exception(("capacidad insuficiente " + placa).c_str());

	capacidad = capacidad - p->getKg();
	paquetes.registrar(p);
}

bool Vehiculo::admiteFragiles()
{
	return true;
}

void Vehiculo::descargar(int idPaq)
{
	Paquete* p = paquetes.buscar(new PaqueteNormal(idPaq));
	if (p == NULL)
		throw exception(("paquete " + to_string(idPaq) + " no encontrado").c_str());

	capacidad = capacidad + p->getKg();
	paquetes.eliminar(p);
}

string Vehiculo::toJsonPtr(Vehiculo* v)
{
	return v->toJson();
}

int Vehiculo::totalKg()
{
	int total = 0;
	for (int i = 0; i < paquetes.getTam(); i++)
	{
		total = total + paquetes[i]->getKg();
	}
	return total;
}

int Vehiculo::cantidadFragiles()
{
	int total = 0;
	for (int i = 0; i < paquetes.getTam(); i++)
	{
		Paquete* p = paquetes[i];
		if (dynamic_cast<PaqueteFragil*>(p))
		{
			total++;
		}
	}
	return total;
}

bool Vehiculo::operator==(Vehiculo* v)
{
	return v->placa == placa;
}

bool Vehiculo::operator==(Vehiculo& v)
{
	return v.placa == placa;
}

int Vehiculo::valorCarga()
{
	int total = 0;
	for (int i = 0; i < paquetes.getTam(); i++)
	{
		total = total + paquetes[i]->getCosto();
	}
	return total;
}
