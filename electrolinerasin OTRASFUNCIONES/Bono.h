#pragma once
#include<iostream>
#include<sstream>
#include<string>
#include"Carga.h"
#include"CargaEstandar.h"

using namespace std;
class Bono
{
protected:
	int kwh;
public:
	Bono(int kwh);
	~Bono();
	int getKwh();
	virtual string toJson() = 0;
	void setKwh(int kwh);
	static string toJsonPtr(Bono* b);
	virtual bool aplicable(Carga* c) = 0;
	void usar(int cantidad);
};

