#include "CentroLogistico.h"

CentroLogistico::CentroLogistico(string nombre)
{
	this->nombre = nombre;
	this->costo = 0;
}

CentroLogistico::~CentroLogistico()
{
}

void CentroLogistico::registrarPaquete(Paquete* p)
{
	if (paquetes.buscar(p) != NULL)
	{
		throw exception(("clave duplicada: " + to_string(p->getId())).c_str());
	}
	paquetes.registrar(p);
}

void CentroLogistico::registrarVehiculo(Vehiculo* v)
{
	if (vehiculos.buscar(v) != NULL)
	{
		throw exception(("clave duplicada: " + v->getPlaca()).c_str());
	}
	vehiculos.registrar(v);
}

string CentroLogistico::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\"" << nombre << "\",\"vehiculos\":" << vehiculos.toJson(Vehiculo::toJsonPtr) << ",\"paquetes\":" << paquetes.toJson(Paquete::toJsonPtr) << "}";
	return ss.str();
}

void CentroLogistico::asignarPaquete(int id, string placa)
{
	Paquete* p = paquetes.buscar(new PaqueteEstandar(id));
	if (p == NULL)
		throw exception(("clave no encontrada: " + to_string(id)).c_str());

	Vehiculo* v = vehiculos.buscar(new Moto(placa));
	if (v == NULL)
		throw exception(("clave no encontrada: " + placa).c_str());

	if (v->acepta(p) == NULL)
		throw exception(("el vehiculo "+placa+ " no acepta el paquete " + to_string(id)).c_str());
	if (v->getPesoAct() + p->getPeso() > v->getCapacMax())
		throw exception(("el vehiculo " + v->getPlaca() + " supero su capacidad").c_str());
	v->registrarPaquete(p);
	v->pesoActual(p->getPeso());
	costo = costo + (p->getPeso() * 1) + p->costoExtra();
}

int CentroLogistico::costoTotalEnvio()
{
	return costo;
}

string CentroLogistico::vehiculoMasPesado()
{
	Vehiculo* mayor = vehiculos.obtener(0);
	for (int i = 0; i < vehiculos.getTam(); i++)
	{
		if (mayor->getPesoAct() < vehiculos.obtener(i)->getPesoAct())
		{
			mayor = vehiculos.obtener(i);
		}
	}
	return mayor->getPlaca();
}



