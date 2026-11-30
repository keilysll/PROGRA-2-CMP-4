#pragma once
#include"ListaEnlazada.h"
#include"Cupon.h"
#include"CuponBebida.h"
#include"Pedido.h"
#include"PedidoBebida.h"
#include"CuponGeneral.h"
#include"PedidoComida.h"

class Cliente
{
private:
	string nombre;
	int saldo;
	ListaEnlazada<Cupon>cupones;
	ListaEnlazada<Pedido>pedidos;
public:
	Cliente(string nombre,int saldo);
	Cliente(string nombre);
	~Cliente();
	ListaEnlazada<Cupon>& getCupones();
	void comprar(Pedido* p);
	string getNombre();
	int getSaldo();
	string toJson();
	void registrarCupon(Cupon* c);
	static string toJsonPtr(Cliente* c);
	bool operator == (Cliente* c);
	bool operator == (Cliente& c);
	static bool ordenarNombreAsc(Cliente* c1, Cliente* c2);
	int totalFacturado();
	int cantidadPedidosComida();
	int totalUnidades();
};

