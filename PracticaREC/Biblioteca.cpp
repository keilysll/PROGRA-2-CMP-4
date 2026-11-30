#include "Biblioteca.h"

Biblioteca::Biblioteca(string nombre)
{
	this->nombre = nombre;
}

Biblioteca::~Biblioteca()
{
}

string Biblioteca::getNombre()
{
	return nombre;
}

string Biblioteca::toJson()
{
	stringstream ss;
	ss << "{\"biblioteca\":\""<<nombre<<"\",\"materiales\":"<<materiales.toJson(Material::toJsonPtr) << "}";
	return ss.str();
}

void Biblioteca::registrarMaterial(Material* m)
{
	materiales.registrar(m);
}

void Biblioteca::registrarUsuario(Usuario* u)
{
	usuarios.registrar(u);
}

Lista<Material>& Biblioteca::getMaterial()
{
	return materiales;
}

void Biblioteca::prestar(string codUsu, string codMater, int fecha)
{
	Usuario* u = usuarios.buscar(new Estudiante(codUsu));
	if (u->tamPrestamos() >= 3)
		throw exception(("el usuario " + codUsu + " alcanzo su limite de prestamos").c_str());

	Material* m = materiales.buscar(new Libro(codMater));
	if (m != NULL && m->getEstado() == true)
	{
		if (u != NULL)
		{
			u->getMateriales()->registrar(m);
			m->setEstado(false);
		}
	}

	else if (m != NULL && m->getEstado() == false)
	{
		throw exception(("material " + codMater + " no disponible").c_str());
	}
	

}

int Biblioteca::calcularMulta(string idUsu, string idMate, int diasUsados)
{
	int multa = 0;
	Usuario* u = usuarios.buscar(new Estudiante(idUsu));
	Material* m = materiales.buscar(new Libro(idMate));
	if (dynamic_cast<Estudiante*>(u))
	{
		if (m->LimiteMax() < diasUsados)
		{
			if (dynamic_cast<Libro*>(m))
			{
				multa = 2 * diasUsados;
			}
			else
			{
				multa = 1 * diasUsados;
			}

		}
	}
	else
		multa = 0;

	return multa;
}
