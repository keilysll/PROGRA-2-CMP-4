#pragma once
#include"Sala.h"
#include"SalaNormal.h"
#include"SalaPremium.h"
#include"Repositorio.h"
class CatalogoSalas
{
private:
	Repositorio<Sala> salas;
public:
	~CatalogoSalas();
	static CatalogoSalas& getInst();
	void registrar(Sala* s);
	void limpiar();
	Sala* buscar(string codigo);

private:
	CatalogoSalas();
};

