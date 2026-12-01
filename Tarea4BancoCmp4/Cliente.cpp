#include "Cliente.h"

Cliente::Cliente(string nombre, int fono)
{
	this->nombre = nombre;
	this->fono = fono;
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

Lista<Credito>& Cliente::getCreditos()
{
	return creditos;
}

void Cliente::pagar(Pago* p)
{
	CuotaFija* cuota = dynamic_cast<CuotaFija*>(p);
	Amortizacion* amort = dynamic_cast<Amortizacion*>(p);

	for (int i = 0; i < creditos.getTam(); i++)
	{
		Credito* c = creditos.obtener(i);
		CreditoCuotaFija* cf = dynamic_cast<CreditoCuotaFija*>(c);
		CreditoCuotaVariable* cv = dynamic_cast<CreditoCuotaVariable*>(c);
		if (cf != NULL && cuota != NULL)
			cf->setDeuda(cf->getDeuda() - cuota->getmontoFijo());
		if (cv != NULL && amort != NULL)
		{
			if (cv->getDeuda() < amort->getMonto())
			{
				throw exception(("El monto que desea pagar " + nombre + " es mayor a la deuda").c_str());
			}
			cv->setDeuda(cv->getDeuda() - amort->getMonto());
		}
			
	}
	pagos.registrar(p);
}

string Cliente::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"fono\":" << fono << ",\"creditos\":"<<creditos.toJson(Credito::toJsonPtr)<<",\"pagos\":"<<pagos.toJson(Pago::toJsonPtr)<<"}";
	return ss.str();
}

string Cliente::toJsonPtr(Cliente* c)
{
	return c->toJson();
}

void Cliente::registrarCreditos(Credito* c)
{
	creditos.registrar(c);
}

bool Cliente::operator==(Cliente* c)
{
	return c->nombre == nombre;
}
