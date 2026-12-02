#pragma once
#include<iostream>
#include<sstream>
#include<string>
using namespace std;
class Carga
{
protected:
	int id;
	int fecha;
	int kwh;
	int costo;
public:
	Carga(int id,int fecha,int kwh);
	~Carga();
	int getId();
	int getFecha();
	int getCosto();
	void setCosto(int costo);
	int getKwhCargado();
	virtual string toJson() = 0;
	static string toJsonPtr(Carga* c);
	virtual int getTarifa() = 0;

};

