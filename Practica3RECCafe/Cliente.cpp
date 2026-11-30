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

ListaEnlazada<Cupon>& Cliente::getCupones()
{
	return cupones;
}

void Cliente::comprar(Pedido* p)
{
	if (p->getCantidad() <= 0)
		throw exception(("cantidad invalida en pedido " + to_string(p->getId())).c_str());

	int CantidadUsado = p->getCantidad();

	bool esBebida = dynamic_cast<PedidoBebida*>(p) != NULL;

	for (int j = 0; j < cupones.getTam(); j++)
	{
		Cupon* c = cupones[j];
		if (dynamic_cast <CuponBebida*>(c))
		{
			if (esBebida)
			{
				int usar;
				if (CantidadUsado < c->getUnidades())
					usar = CantidadUsado;
				else
					usar = c->getUnidades();
				CantidadUsado = CantidadUsado - usar;
			}
		}
		else
		{
			int usar;
			if (CantidadUsado < c->getUnidades())
				usar = CantidadUsado;
			else
				usar = c->getUnidades();
			CantidadUsado = CantidadUsado - usar;
		}
		
	}
	int pagar = CantidadUsado * p->getCosto();

	if (saldo < pagar)
		throw exception(("saldo insuficiente "+nombre+" en pedido "+ to_string(p->getId())).c_str());
	
	CantidadUsado = p->getCantidad();
	
	for (int j = 0; j < cupones.getTam(); j++)
	{
		Cupon* c = cupones[j];
		if (dynamic_cast <CuponBebida*>(c))
		{
			if (esBebida)
			{
				int usar;
				if (CantidadUsado < c->getUnidades())
					usar = CantidadUsado;
				else
					usar = c->getUnidades();
				c->setUnidades(c->getUnidades() - usar);
				CantidadUsado = CantidadUsado - usar;
			}
		}
		else
		{
			int usar;
			if (CantidadUsado < c->getUnidades())
				usar = CantidadUsado;
			else
				usar = c->getUnidades();
			c->setUnidades(c->getUnidades() - usar);
			CantidadUsado = CantidadUsado - usar;
		}

	}

	saldo = saldo - pagar;
	p->setCosto(pagar);
	pedidos.registrar(p);
}

string Cliente::getNombre()
{
	return nombre;
}

int Cliente::getSaldo()
{
	return saldo;
}

string Cliente::toJson()
{
	stringstream ss;
	ss <<"{\"nombre\":\""<<nombre<<"\",\"saldo\":" << saldo << ",\"cupones\":"<<cupones.toJson(Cupon::toJsonPtr)<<",\"pedidos\":"<<pedidos.toJson(Pedido::toJsonPtr)<<"}" ;
	return ss.str();
}

void Cliente::registrarCupon(Cupon* c)
{
	cupones.registrar(c);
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
	return c.nombre == nombre;
}

bool Cliente::ordenarNombreAsc(Cliente* c1, Cliente* c2)
{
	return c1->getNombre() > c2->getNombre();
}

int Cliente::totalFacturado()
{
	int total = 0;
	for (int i = 0; i < pedidos.getTam(); i++)
	{
		total = total + pedidos[i]->getCosto();
	}
	return total;
}

int Cliente::cantidadPedidosComida()
{
	int cont = 0;
	for (int i = 0; i< pedidos.getTam(); i++)
	{
		Pedido* p = pedidos[i];
		if (dynamic_cast<PedidoComida*>(p))
		{
			cont++;
		}
	}
	return cont;
}

int Cliente::totalUnidades()
{
	int t = 0;
	for (int i = 0; i < pedidos.getTam(); i++)
		t += pedidos[i]->getCantidad();
	return t;
}
