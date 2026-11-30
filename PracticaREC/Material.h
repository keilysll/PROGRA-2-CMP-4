#pragma once
#include <iostream>
#include<sstream>
#include<string>
using namespace std;
class Material
{
protected:
	string codigo;
	string titulo;
	bool estado;
public:
	Material(string codigo,string titulo);
	~Material();
	string getCodigo();
	string getTitulo();
	virtual string toJson() = 0;
	virtual int LimiteMax() = 0;
	static string toJsonPtr(Material * m);
	bool operator == (Material* m);
	bool getEstado();
	void setEstado(bool estado);

};

