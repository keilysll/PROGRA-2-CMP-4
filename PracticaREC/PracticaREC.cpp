#include "Biblioteca.h"

#include <iostream>
#include<sstream>
#include<string>
using namespace std;

int pregunta1()
{
	cout << "----Pregunta 1----" << endl;
	cout << "{\"biblioteca\":\"Central\",\"materiales\":[{\"codigo\":\"L1\",\"titulo\":\"C++ Moderno\",\"tipo\":\"libro\",\"autor\":\"Bjarne\"},{\"codigo\":\"R1\",\"titulo\":\"National Geographic\",\"tipo\":\"revista\",\"edicion\":150},{\"codigo\":\"L2\",\"titulo\":\"Clean Code\",\"tipo\":\"libro\",\"autor\":\"Robert\"}]}" << endl;
	string error1, error2, error3;
	Biblioteca b("Central");
	try {
		// Registrar materiales
		b.registrarMaterial(new Libro("L1", "C++ Moderno", "Bjarne"));
		b.registrarMaterial(new Revista("R1", "National Geographic", 150));
		b.registrarMaterial(new Libro("L2", "Clean Code", "Robert"));

		// Registrar usuarios
		b.registrarUsuario(new Estudiante("E1", "Ana"));
		b.registrarUsuario(new Docente("D1", "Luis"));

		// Ana (Estudiante) pide 4 libros (su límite es 3)
		b.prestar("E1", "L1", 20261120);
		b.prestar("E1", "R1", 20261120);
		b.prestar("E1", "L2", 20261120);
		// Esto debe fallar por límite
		b.prestar("E1", "L3", 20261120);
	}
	catch (exception& e) {
		error1 = e.what();
	}
	try {
		// Luis (Docente) pide un libro ya prestado (L1)
		b.prestar("D1", "L1", 20261121);
	}
	catch (exception& e) {
		error2 = e.what();
	}
	try {
		// Calcular multa
		int multaAna = b.calcularMulta("E1", "L1", 5); // Estudiante + Libro = 2 Bs/dia * 5 = 10
		int multaAnaRevista = b.calcularMulta("E1", "R1", 3); // Estudiante + Revista = 1 Bs/dia * 3 = 3
		int multaLuis = b.calcularMulta("D1", "L2", 10); // Docente = 0
		cout << "Multas -> Ana Libro: " << multaAna << " | Ana Revista: " << multaAnaRevista << " | Luis: " << multaLuis << endl;
	}
	catch (exception& e) {
		error3 = e.what();
	}

	// Mostrar las excepciones capturadas (ANTES del if)
	cout << "error1: " << error1 << endl;
	cout << "error2: " << error2 << endl;
	cout << "error3: " << error3 << endl;

	if (error1 == "el usuario E1 alcanzo su limite de prestamos" &&
		error2 == "material L1 no disponible" &&
		error3 == "" &&
		// El JSON debe salir así:
		b.toJson() == "{\"biblioteca\":\"Central\",\"materiales\":[{\"codigo\":\"L1\",\"titulo\":\"C++ Moderno\",\"tipo\":\"libro\",\"autor\":\"Bjarne\"},{\"codigo\":\"R1\",\"titulo\":\"National Geographic\",\"tipo\":\"revista\",\"edicion\":150},{\"codigo\":\"L2\",\"titulo\":\"Clean Code\",\"tipo\":\"libro\",\"autor\":\"Robert\"}]}")
	{
		cout << "Resultado: correcto" << endl;
		return 20;
	}
	cout << "Resultado: incorrecto" << endl;
	return 0;
}

int main()
{
	int nota = pregunta1();
	cout << "\n====================" << endl;
	cout << "===> NOTA: " << nota << "/20" << endl;
	cout << "====================" << endl;
	system("pause");
	return 0;
}