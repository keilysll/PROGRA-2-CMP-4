#pragma once
#include"Credito.h"
#include"CreditoCuotaFija.h"
#include"CreditoCuotaVariable.h"
#include"Amortizacion.h"
#include"Pago.h"
#include"CuotaFija.h"
#include"Lista.h"
class Cliente
{
private:
	string nombre; 
	int fono;
	Lista<Credito> creditos;
	Lista<Pago> pagos;
public:
	Cliente(string nombre, int fono);
	Cliente(string nombre);
	~Cliente();
	string getNombre();
	Lista<Credito>& getCreditos();
	void pagar(Pago* p);
	string toJson();
	static string toJsonPtr(Cliente* c);
	void registrarCreditos(Credito* c);
	bool operator ==(Cliente* c);


};

