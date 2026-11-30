#pragma once
#include <iostream>
#include <string>
#include <sstream>
using namespace std;
class Paquete
{
protected:
	int id;
	int kg;
	int costo;
public:
	Paquete(int id,int kg);
	~Paquete();
	int getId();
	int getKg();
	int getCosto();
	virtual string toJson() = 0;
	static string toJsonPtr(Paquete* p);
	bool operator == (Paquete* p);
	bool operator == (Paquete& p);
	int totalKg();
};

