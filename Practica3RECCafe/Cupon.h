#pragma once
#include <iostream>
#include <sstream>
#include <string>
using namespace std;
class Cupon
{
protected:
	int unidades;
public:
	Cupon(int unidades);
	~Cupon();
	int getUnidades();
	void setUnidades(int unidades);
	virtual string toJson() = 0;
	static string toJsonPtr(Cupon* c);
};

