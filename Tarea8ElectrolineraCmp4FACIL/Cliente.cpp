#include "Cliente.h"

Cliente::Cliente(string nombre, int saldo)
{
	this->nombre = nombre;
	this->saldo = saldo;
}

Cliente::Cliente(string nombre)
{
	this->nombre = nombre;
}

Cliente::~Cliente()
{
}

string Cliente::getNombre()
{
	return nombre;
}

ListaEnlazada<Bono>& Cliente::getBonos()
{
	return bonos;
}

int Cliente::getSaldo()
{
	return saldo;
}

void Cliente::setSaldo(int saldo)
{
	this->saldo = saldo;
}

void Cliente::cargar(Carga* c)
{
	// 1. validar
	if (c->getKwhCargado() <= 0)
		throw exception(("kwh invalido en la carga " + to_string(c->getId())).c_str());

	// 2. cuantos kWh pueden cubrir los bonos
	int disponible = 0;
	for (int i = 0; i < bonos.getTam(); i++)
		if (bonos[i]->aplicable(c))
			disponible += bonos[i]->getKwh();

	// 3. cuanto hay que pagar con saldo
	int falta = c->getKwhCargado() - disponible;
	if (falta < 0) falta = 0;
	int costo = falta * c->getTarifa();

	if (saldo < costo)
		throw exception(("saldo insuficiente " + nombre + " no pudo realizar la carga " + to_string(c->getId())).c_str());

	// 4. gastar los bonos
	int pendiente = c->getKwhCargado();
	for (int i = 0; i < bonos.getTam(); i++)
	{
		if (bonos[i]->aplicable(c) && pendiente > 0)
		{
			int cubre = min(pendiente, bonos[i]->getKwh());
			bonos[i]->usar(cubre);
			pendiente -= cubre;
		}
	}
	// 5. cobrar y registrar
	saldo -= costo;
	c->setCosto(costo);
	cargas.registrar(c);
}

void Cliente::registrarBono(Bono* b)
{
	bonos.registrar(b);
}

string Cliente::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"saldo\":" << saldo << ",\"bonos\":"<<bonos.toJson(Bono::toJsonPtr)<<",\"cargas\":"<<cargas.toJson(Carga::toJsonPtr)<<"}";
	return ss.str();
}

string Cliente::toJsonPtr(Cliente* c)
{
	return c->toJson();
}

bool Cliente::operator==(Cliente* c)
{
	return c->nombre == nombre;
}

bool Cliente::operator==(Cliente& c)
{
	return c.nombre ==nombre;
}

bool Cliente::ordenarNombre(Cliente* c1, Cliente* c2)
{
	return c1->getNombre() > c2->getNombre();
}

int Cliente::totalFacturado()
{
	int total = 0;
	for (int i = 0; i < cargas.getTam(); i++)
	{
		total = total + cargas[i]->getCosto();
	}
	return total;
}

int Cliente::cantidadCargasRapidas()
{
	int cont = 0;
	for (int i = 0; i < cargas.getTam(); i++)
	{
		if (dynamic_cast<CargaRapida*>(cargas[i]))
		{
			cont++;
		}
	}
	return cont;
}

int Cliente::totalKWH()
{
	int total = 0;
	for (int i = 0; i < cargas.getTam(); i++)
	{
		total = total + cargas[i]->getKwhCargado();
	}
	return total;
}
