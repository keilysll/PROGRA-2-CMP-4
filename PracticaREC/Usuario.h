#pragma once
#include <iostream>
#include<sstream>
#include<string>
#include"Lista.h"
#include"Material.h"
#include"Libro.h"
#include"Revista.h"
using namespace std;
class Usuario
{
protected:
	string id;
	string nombre;
	Lista<Material>materiales;
	
public:
	Usuario(string id,string nombre);
	~Usuario();
	string getId();
	string getNombre();
	virtual string toJson() = 0;
	bool operator == (Usuario* u);
	Lista<Material>* getMateriales();
	void registrarPrestamoMaterial(Material* m);
	int tamPrestamos();


};

