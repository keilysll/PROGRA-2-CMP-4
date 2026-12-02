#pragma once
#include"Carga.h"
#include"CargaEstandar.h"
#include"CargaRapida.h"
#include"Bono.h"
#include"BonoEstandar.h"
#include"BonoUniversal.h"
#include"ListaEnlazada.h"
class Cliente
{
private:
	string nombre;
	int saldo;
	ListaEnlazada<Bono>bonos;
	ListaEnlazada<Carga>cargas;
public:
	Cliente(string nombre, int saldo);
	Cliente(string nombre);
	~Cliente();
	string getNombre();
	ListaEnlazada<Bono>& getBonos();
	int getSaldo();
	void setSaldo(int saldo);
	void cargar(Carga* c);
	void registrarBono(Bono* b);
	string toJson();
	static string toJsonPtr(Cliente* c);
	bool operator==(Cliente* c);
	bool operator==(Cliente& c);
	static bool ordenarNombre(Cliente* c1, Cliente* c2);
	int totalFacturado();
	int cantidadCargasRapidas();
	int totalKWH();
};

