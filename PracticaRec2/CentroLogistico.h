#pragma once
#include"Vehiculo.h"
#include"Camion.h"
#include"Furgoneta.h"
#include"Moto.h"
#include"PaqueteEstandar.h"
#include"PaqueteFragil.h"
#include"PaqueteRefrigerado.h"
#include"Paquete.h"
#include"Lista.h"
class CentroLogistico
{
private:
	string nombre;
	Lista<Paquete> paquetes;
	Lista<Vehiculo> vehiculos;
	int costo;
public:
	CentroLogistico(string nombre);
	~CentroLogistico();
	void registrarPaquete(Paquete* p);
	void registrarVehiculo(Vehiculo* v);
	string toJson();
	void asignarPaquete(int id,string placa);
	int costoTotalEnvio();
	string vehiculoMasPesado();
	template<class T> int contarPaquetes();
};

template<class T>
inline int CentroLogistico::contarPaquetes()
{
	int cont = 0;
	for (int i = 0; i < paquetes.getTam(); i++)
	{
		if (dynamic_cast<T*>(paquetes.obtener(i)))
		{
			cont++;
		}
	}
	return cont;
}
