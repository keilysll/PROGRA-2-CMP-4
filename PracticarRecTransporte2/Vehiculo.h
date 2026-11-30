#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include"Paquete.h"
#include"PaqueteFragil.h"
#include"PaqueteNormal.h"
#include"ListaEnlazada.h"
using namespace std;
class Vehiculo
{
protected:
	string placa;
	int capacidad;
	ListaEnlazada<Paquete> paquetes;
public:
	Vehiculo(string placa);
	~Vehiculo();
	string getPlaca();
	int getCapac();
	void setCapacidad(int capacidad);
	void cargar(Paquete* p);
	virtual string toJson() = 0;
	virtual bool admiteFragiles();
	void descargar(int idPaq);
	static string toJsonPtr(Vehiculo* v);
	int totalKg();
	int cantidadFragiles();
	bool operator==(Vehiculo* v);
	bool operator==(Vehiculo& v);
	int valorCarga();
};

