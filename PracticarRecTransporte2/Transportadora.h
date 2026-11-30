#pragma once
#include"Vehiculo.h"
#include"Furgon.h"
#include"Camion.h"
#include"ListaEnlazada.h"
class Transportadora
{
private:
	string nombre;
	ListaEnlazada<Vehiculo>vehiculos;

public:
	Transportadora(string nombre);
	~Transportadora();
	string getNombre();
	string toJson();
	void operator +=(Vehiculo* v);
	void cargar(string placa, Paquete* p);
	template<class T> int contar();
	int totalKg();
	int cantidadFragiles();
	int valorCarga();
};

template<class T>
inline int Transportadora::contar()
{
	int cont = 0;
	for (int i = 0; i < vehiculos.getTam(); i++)
	{
		if (dynamic_cast<T*>(vehiculos[i]))
		{
			cont++;
		}
	}
	return cont;
}
