#pragma once
#include<iostream>
#include<sstream>
#include<string>
using namespace std;
class Credito
{
protected:
	int deudaCuotaFija;
public:
	Credito(int deudaCuotaFija);
	~Credito();
	virtual string toJson() = 0;
	int getDeuda();
	void setDeuda(int deudaCuotaFija);
	static string toJsonPtr(Credito* c);
};

