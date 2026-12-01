#pragma once
#include <iostream>
#include <string>
#include<sstream>
using namespace std;
class Sala
{
protected:
	string codigo;
	int capacidad;
public:
	Sala(string codigo,int capacidad);
	~Sala();
	virtual string toJson() = 0;
	string getClave();
	int getCapac();
	virtual int costo(int cantidad) = 0;

};

