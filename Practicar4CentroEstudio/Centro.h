#pragma once
#include"Usuario.h"
#include"UsuarioBasico.h"
#include"UsuarioPlus.h"
#include"Repositorio.h"
class Centro
{
private:
	string nombre;
	Repositorio<Usuario> usuarios;
public:
	Centro(string nombre);
	~Centro();
	string getNombre();
	string toJson();
	void operator+=(Usuario* u);
	template <class T> int contar();
	void reservar(string nombre, int id, string sala,int capac);
	void cancelar(string nombre, int id);
	int totalFacturado();
	int reservasPremium();
	int personasReservadas();
};

template<class T>
inline int Centro::contar()
{
	int cont = 0;
	for (int i = 0; i < usuarios.size(); i++)
	{
		if (dynamic_cast<T*>(usuarios.obtener(i)))
		{
			cont++;
		}
	}
	return cont;
}
