#pragma once
#include<iostream>
#include<string>
#include<sstream>
using namespace std;
class Paquete
{
protected:
	int id;
	int peso;
	string destino;
public:
	Paquete(int id,int peso,string destino);
	~Paquete();
	int getId();
	int getPeso();
	string getDestino();
	virtual int costoExtra() = 0;
	virtual string toJson() = 0;
	virtual string tipo () = 0;
	static string toJsonPtr(Paquete* p);
	bool operator==(Paquete& otro);
	bool operator==(Paquete* p);


};

