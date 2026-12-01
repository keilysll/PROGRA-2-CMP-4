#include "Banco.h"

Banco::Banco(string nombre, string direccion)
{
	this->nombre = nombre;
	this->direccion = direccion;
}

Banco::~Banco()
{
}

void Banco::registrarCliente(string nombre, int telef)
{
	clientes.registrar(new Cliente(nombre, telef));
}

void Banco::registrarCredito(string nombre, Credito* c)
{
	Cliente* cli = clientes.buscar(new Cliente(nombre));
	cli->registrarCreditos(c);
}

void Banco::registrarPago(string nombre, int id, int fecha, int monto)
{
	Cliente* cli = clientes.buscar(new Cliente(nombre));
	cli->pagar(new Amortizacion(id, fecha, monto));
}

void Banco::registrarPago(string nombre, int id, int fecha)
{
	Cliente* cli = clientes.buscar(new Cliente(nombre));
	cli->pagar(new CuotaFija(id, fecha));
}

string Banco::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"dirreccion\":\"" << direccion << "\",\"clientes\":"<<clientes.toJson(Cliente::toJsonPtr)<<"}";
	return ss.str();
}
