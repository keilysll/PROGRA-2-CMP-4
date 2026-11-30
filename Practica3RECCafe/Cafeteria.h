#pragma once
#include"Cliente.h"
#include"ListaEnlazada.h"
class Cafeteria
{
private:
	string nombre;
	ListaEnlazada<Cliente>clientes;
public:
	Cafeteria(string nombre);
	~Cafeteria();
	void operator+=(Cliente* c);
	void registrarCupon(string nombre, Cupon* c);
	void comprar(string nombre, Pedido* p);
	string toJson();
	int totalFacturado();
	int cantidadPedidosComida();
	string clienteMayorConsumo();
};

