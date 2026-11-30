#pragma once
#include"Libro.h"
#include"Material.h"
#include"Revista.h"
#include"Lista.h"
#include"Docente.h"
#include"Estudiante.h"
#include"Usuario.h"

class Biblioteca
{
private:
	string nombre;
	Lista<Material>materiales;
	Lista<Usuario>usuarios;
public:
	Biblioteca(string nombre);
	~Biblioteca();
	string getNombre();
	string toJson();
	void registrarMaterial(Material* m);
	void registrarUsuario(Usuario* u);
	Lista<Material>& getMaterial();
	void prestar(string codUsu, string codMater, int fecha);
	int calcularMulta(string idUsu,string idMate,int diasUsados);
};

