#include "Usuario.h"

Usuario::Usuario(string nombre, int saldo)
{
	this->nombre = nombre;
	this->saldo = saldo;
}

Usuario::~Usuario()
{
}

string Usuario::getNombre()
{
	return nombre;
}

string Usuario::getClave()
{
	return nombre;
}

int Usuario::getSaldo()
{
	return saldo;
}

void Usuario::reservar(int id, string codigo, int personas)
{
	if (personas <= 0)
		throw exception(("cantidad invalida en reserva " + to_string(id)).c_str());

	Sala* s = CatalogoSalas::getInst().buscar(codigo);
	if (dynamic_cast<SalaPremium*>(s) != NULL && !puedePremium())
	{
		throw exception((nombre +" no puede reservar salas premium").c_str());
	}
	if (personas > s->getCapac())
		throw exception(("capacidad excedida en reserva "+ to_string(id)).c_str());


	int costo = calcularCosto(s,personas);
	if (saldo < costo)
		throw exception(("saldo insuficiente " + nombre + " en reserva " + to_string(id)).c_str());

	reservas.agregar(new Reserva(id, s, personas,costo));
	saldo = saldo - costo;
}

int Usuario::cancelar(int id)
{
	for (int i = 0; i < reservas.size(); i++)
	{
		Reserva* r = reservas.obtener(i);
		if (r->getId() == id)
		{
			int costo = r->getCosto();
			reservas.eliminar(r->getClave());
			saldo += costo;
			return costo;
		}
	}
	throw exception(("reserva " + to_string(id) + " no encontrada").c_str());
}

int Usuario::totalFacturado()
{
	int total = 0;
	for (int i = 0; i < reservas.size(); i++)
	{
		total = total + reservas.obtener(i)->getCosto();
	}
	return total;
}

int Usuario::reservasPremium()
{
	int cant = 0;
	for (int i = 0; i < reservas.size(); i++)
	{
		if (dynamic_cast<SalaPremium*>(reservas.obtener(i)->getSala()) != NULL)
			cant++;
	}
	return cant;
}

int Usuario::personasReservadas()
{
	int cant = 0;
	for (int i = 0; i < reservas.size(); i++)
	{
		cant = cant + reservas.obtener(i)->getPersonas();
	}
	return cant;
}



