#pragma once
#include"Cliente.h"
#include"Lista.h"
class Banco
{
private:
	string nombre;
	string direccion;
	Lista<Cliente>clientes;
public:
	Banco(string nombre, string direccion);
	~Banco();
	void registrarCliente(string nombre, int telef);
	void registrarCredito(string nombre, Credito* c);
	void registrarPago(string nombre, int id, int fecha , int monto);
	void registrarPago(string nombre, int id, int fecha);
	string toJson();
};

