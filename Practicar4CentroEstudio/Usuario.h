#pragma once
#include"Reserva.h"
#include"Repositorio.h"
#include"CatalogoSalas.h"
class Usuario
{
protected:
	string nombre;
	int saldo;
	Repositorio<Reserva>reservas;
public:
	Usuario(string nombre,int saldo);
	~Usuario();
	string getNombre();
	string getClave();
	int getSaldo();
	virtual string toJson() = 0;
	void reservar(int id, string codigo, int personas);
	virtual bool puedePremium() = 0;
	virtual int calcularCosto(Sala* sala, int personas) = 0;
	int cancelar(int id);
	int totalFacturado();
	int reservasPremium();
	int personasReservadas();
};

