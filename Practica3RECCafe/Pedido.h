#pragma once
#include <iostream>
#include <sstream>
#include <string>
using namespace std;
class Pedido
{
protected:
	int id;
	int cantidad;
	int costo;
public:
	Pedido(int id, int cantidad);
	~Pedido();
	int getId();
	int getCantidad();
	int getCosto();
	virtual string toJson() = 0;
	static string toJsonPtr(Pedido* p);
	void setCosto(int costo);
};

