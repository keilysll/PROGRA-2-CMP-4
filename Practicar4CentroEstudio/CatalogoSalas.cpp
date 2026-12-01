#include "CatalogoSalas.h"

CatalogoSalas::CatalogoSalas()
{
}

CatalogoSalas::~CatalogoSalas()
{
}

CatalogoSalas& CatalogoSalas::getInst()
{
	static CatalogoSalas inst;
	return inst;
}

void CatalogoSalas::registrar(Sala* s)
{
	salas.agregar(s);
}

void CatalogoSalas::limpiar()
{
	salas.limpiar();
}

Sala* CatalogoSalas::buscar(string codigo)
{
	Sala* s  = salas.buscar(codigo);
	if(s == NULL)
	  throw exception(("clave no encontrada: " + codigo).c_str());

	return s;
}

