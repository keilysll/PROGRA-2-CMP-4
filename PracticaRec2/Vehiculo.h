#pragma once
#include<iostream>
#include<string>
#include<sstream>
#include"Paquete.h"
#include"PaqueteEstandar.h"
#include"PaqueteFragil.h"
#include"PaqueteRefrigerado.h"
#include"Lista.h"
using namespace std;
class Vehiculo
{
protected:
	string placa;
	int capacMax;
	int pesoAct;
	Lista<Paquete> paquetes;
public:
	Vehiculo(string placa,int capacMax);
	~Vehiculo();
	string getPlaca();
	int getCapacMax();
	int getPesoAct();
	virtual bool acepta(Paquete* p) = 0;
	virtual string tipo() = 0;
	virtual string toJson() = 0 ;
	static string toJsonPtr(Vehiculo* v);
	bool operator==(Vehiculo& otro);
	bool operator==(Vehiculo* v);
	void registrarPaquete(Paquete* p);
	int pesoActual(int PesoPaq);
};

