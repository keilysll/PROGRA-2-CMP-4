#pragma once
#include "Sala.h"
class Reserva
{
private:
	int id;
	Sala* sala;
	int personas;
	int costo;
public:
	Reserva(int id, Sala* sala, int personas,int costo);
	Reserva(int id);
	~Reserva();
	string getClave();
	int getId();
	Sala* getSala();
	int getPersonas();
	int getCosto();
	string toJson();
	bool operator ==(Reserva* r);
	bool operator ==(Reserva& r);
	int totalFacturado();
};