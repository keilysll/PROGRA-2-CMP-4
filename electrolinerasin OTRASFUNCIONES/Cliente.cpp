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
	if (c->getKwhCargado() <= 0)
	{
		throw exception(("kwh invalido en la carga " + to_string(c->getId())).c_str());
	}
		
	int disponible = 0;
	for (int i = 0; i < bonos.getTam(); i++)
	{
		Bono* b = bonos[i];
		if (b->aplicable(c))
		{
			disponible = disponible + b->getKwh();
		}
	}
	int falta = c->getKwhCargado() - disponible;
	if (falta < 0) falta = 0;
	int costo = falta * c->getTarifa();
	if (saldo < costo)
		throw exception(("saldo insuficiente " + nombre + " no pudo realizar la carga " + to_string(c->getId())).c_str());

	int pendiente = c->getKwhCargado();
	for (int i = 0; i < bonos.getTam(); i++)
	{
		Bono* b = bonos[i];
		if (b->aplicable(c))
		{
			int cubre = pendiente;
			if (b->getKwh() < pendiente)
			{
				cubre = b->getKwh();
			}
			b->usar(cubre);
			pendiente = pendiente - cubre;
		}
	}
	
	saldo = saldo - costo;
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
