/*
Una empresa de logística desea gestionar el envío de paquetes a través de su flota de vehiculos.
Se debe considerar:
- Registrar paquetes y vehiculos en un centro logistico.
- Asignar paquetes a vehiculos validando compatibilidad y capacidad.
- Calcular costos de envio y obtener reportes.

JERARQUIA OBLIGATORIA
- Paquete (Abstracta): metodos virtuales puros costoExtra(), tipo(), toJson().
  Atributos: id (int), peso (int), destino (string).
	- PaqueteEstandar: costoExtra 0, tipo "estandar".
	- PaqueteFragil: costoExtra 50, tipo "fragil".
	- PaqueteRefrigerado: costoExtra 100, tipo "refrigerado".
- Vehiculo (Abstracta): metodos virtuales puros acepta(Paquete* p), tipo(), toJson().
  Atributos: placa (string), capacidadMaxima (int), pesoActual (int).
	- Moto: capacidad 50. Solo acepta PaqueteEstandar.
	- Camion: capacidad 5000. Acepta PaqueteEstandar y PaqueteFragil (no refrigerados).
	- Furgoneta: capacidad 500. Acepta todo tipo de paquetes.
- CentroLogistico: tiene nombre, un Repositorio<Paquete> y un Repositorio<Vehiculo>.
  Ademas, guarda una lista de asignaciones (o un contador) para los envios exitosos.

REGLAS (Uso de dynamic_cast OBLIGATORIO en acepta)
1. Registro: Si se intenta registrar un paquete o vehiculo con un ID/placa duplicada,
   lanzar "clave duplicada: <clave>".
2. Asignacion: CentroLogistico::asignarPaquete(int idPaquete, string placa).
   - Si el paquete o el vehiculo no existen: "clave no encontrada: <clave>".
   - Si el vehiculo no acepta el paquete (usando dynamic_cast en acepta):
	 "el vehiculo <placa> no acepta el paquete <id>".
   - Si el vehiculo excede su capacidad de peso sumando el nuevo paquete:
	 "el vehiculo <placa> supero su capacidad".
   - Si todo es valido, se suma el peso al vehiculo y se registra la asignacion.
3. Costos: CentroLogistico::costoTotalEnvio().
   - Suma el costo base por peso (1 Bs por cada kg del paquete) mas el costoExtra() del paquete.
   - Nota: Solo se suman los paquetes que hayan sido asignados exitosamente a un vehiculo.
4. Reportes:
   - contarPaquetes<T>(): cuenta los paquetes del tipo T (incluyendo herencia).
   - vehiculoMasPesado(): devuelve la placa del vehiculo con mayor pesoActual.
*/
#include<iostream>
#include<string>
#include<sstream>
using namespace std;
#include "CentroLogistico.h"

int pregunta1()
{
	cout << "----Pregunta 1----" << endl;
	cout<< "{\"nombre\":\"LogiRed\",\"vehiculos\":[{\"placa\":\"M1\",\"tipo\":\"moto\",\"capacidadMaxima\":50,\"pesoActual\":0},{\"placa\":\"C1\",\"tipo\":\"camion\",\"capacidadMaxima\":5000,\"pesoActual\":0}],\"paquetes\":[{\"id\":1,\"peso\":10,\"destino\":\"La Paz\",\"tipo\":\"estandar\",\"costoExtra\":0},{\"id\":2,\"peso\":20,\"destino\":\"Santa Cruz\",\"tipo\":\"fragil\",\"costoExtra\":50}]}" <<endl;
	string error1, error2;
	CentroLogistico c("LogiRed");
	try {
		c.registrarPaquete(new PaqueteEstandar(1, 10, "La Paz"));
		c.registrarPaquete(new PaqueteFragil(2, 20, "Santa Cruz"));
		c.registrarPaquete(new PaqueteFragil(2, 30, "Cochabamba")); // Duplicado
	}
	catch (exception& e) {
		error1 = e.what();
	}
	try {
		c.registrarVehiculo(new Moto("M1", 50));
		c.registrarVehiculo(new Camion("C1", 5000));
		c.registrarVehiculo(new Moto("M1", 40)); // Duplicado
	}
	catch (exception& e) {
		error2 = e.what();
	}
	string result = c.toJson();
	cout << result << endl;
	cout << error1 << endl;
	cout << error2 << endl;
	if (error1 == "clave duplicada: 2" && error2 == "clave duplicada: M1"
		&& result == "{\"nombre\":\"LogiRed\",\"vehiculos\":[{\"placa\":\"M1\",\"tipo\":\"moto\",\"capacidadMaxima\":50,\"pesoActual\":0},{\"placa\":\"C1\",\"tipo\":\"camion\",\"capacidadMaxima\":5000,\"pesoActual\":0}],\"paquetes\":[{\"id\":1,\"peso\":10,\"destino\":\"La Paz\",\"tipo\":\"estandar\",\"costoExtra\":0},{\"id\":2,\"peso\":20,\"destino\":\"Santa Cruz\",\"tipo\":\"fragil\",\"costoExtra\":50}]}")
	{
		cout << "Resultado: correcto" << endl;
		return 20;
	}
	cout << "Resultado: incorrecto" << endl;
	return 0;
}

int pregunta2()
{
	cout << "----Pregunta 2----" << endl;
	cout<< "{\"nombre\":\"LogiRed\",\"vehiculos\":[{\"placa\":\"M1\",\"tipo\":\"moto\",\"capacidadMaxima\":50,\"pesoActual\":10},{\"placa\":\"C1\",\"tipo\":\"camion\",\"capacidadMaxima\":5000,\"pesoActual\":0},{\"placa\":\"F1\",\"tipo\":\"furgoneta\",\"capacidadMaxima\":500,\"pesoActual\":0}],\"paquetes\":[{\"id\":1,\"peso\":10,\"destino\":\"La Paz\",\"tipo\":\"estandar\",\"costoExtra\":0},{\"id\":2,\"peso\":20,\"destino\":\"Santa Cruz\",\"tipo\":\"fragil\",\"costoExtra\":50},{\"id\":3,\"peso\":30,\"destino\":\"Oruro\",\"tipo\":\"refrigerado\",\"costoExtra\":100}]}" <<endl;
	string error1, error2, error3;
	CentroLogistico c("LogiRed");
	try {
		c.registrarPaquete(new PaqueteEstandar(1, 10, "La Paz"));
		c.registrarPaquete(new PaqueteFragil(2, 20, "Santa Cruz"));
		c.registrarPaquete(new PaqueteRefrigerado(3, 30, "Oruro"));
		c.registrarVehiculo(new Moto("M1", 50));
		c.registrarVehiculo(new Camion("C1", 5000));
		c.registrarVehiculo(new Furgoneta("F1", 500));
	}
	catch (exception& e) {
		error1 = e.what();
	}
	try {
		c.asignarPaquete(1, "M1"); // OK, estandar en moto
		c.asignarPaquete(2, "M1"); // Falla, moto no acepta fragil
	}
	catch (exception& e) {
		error2 = e.what();
	}
	try {
		c.asignarPaquete(3, "C1"); // Falla, camion no acepta refrigerado
	}
	catch (exception& e) {
		error3 = e.what();
	}

	string result = c.toJson();
	cout << result << endl;
	cout << error1 << endl;
	cout << error2 << endl;
	cout << error3 << endl;
	if (error1 == "" && error2 == "el vehiculo M1 no acepta el paquete 2"
		&& error3 == "el vehiculo C1 no acepta el paquete 3"
		&& result == "{\"nombre\":\"LogiRed\",\"vehiculos\":[{\"placa\":\"M1\",\"tipo\":\"moto\",\"capacidadMaxima\":50,\"pesoActual\":10},{\"placa\":\"C1\",\"tipo\":\"camion\",\"capacidadMaxima\":5000,\"pesoActual\":0},{\"placa\":\"F1\",\"tipo\":\"furgoneta\",\"capacidadMaxima\":500,\"pesoActual\":0}],\"paquetes\":[{\"id\":1,\"peso\":10,\"destino\":\"La Paz\",\"tipo\":\"estandar\",\"costoExtra\":0},{\"id\":2,\"peso\":20,\"destino\":\"Santa Cruz\",\"tipo\":\"fragil\",\"costoExtra\":50},{\"id\":3,\"peso\":30,\"destino\":\"Oruro\",\"tipo\":\"refrigerado\",\"costoExtra\":100}]}")
	{
		cout << "Resultado: correcto" << endl;
		return 25;
	}
	cout << "Resultado: incorrecto" << endl;
	return 0;
}

int pregunta3()
{
	cout << "----Pregunta 3----" << endl;
	string error1, error2;
	CentroLogistico c("LogiRed");
	try {
		c.registrarPaquete(new PaqueteEstandar(1, 10, "La Paz"));
		c.registrarPaquete(new PaqueteEstandar(2, 40, "El Alto"));
		c.registrarVehiculo(new Moto("M1", 50));
	}
	catch (exception& e) { error1 = e.what(); }

	try {
		c.asignarPaquete(1, "M1"); // 10kg, OK
		c.asignarPaquete(2, "M1"); // 10 + 40 = 50kg, OK (justo en el limite)
		c.registrarPaquete(new PaqueteEstandar(3, 5, "Sucre"));
		c.asignarPaquete(3, "M1"); // 50 + 5 = 55kg, Falla
	}
	catch (exception& e) { error2 = e.what(); }

	// Costo total: paquete 1 (10*1 + 0) + paquete 2 (40*1 + 0) = 50
	int costo = c.costoTotalEnvio();

	cout << "CostoTotal: " << costo << endl;
	cout << error1 << endl;
	cout << error2 << endl;
	if (error1 == "" && error2 == "el vehiculo M1 supero su capacidad"
		&& costo == 50 && c.contarPaquetes<PaqueteEstandar>() == 3)
	{
		cout << "Resultado: correcto" << endl;
		return 25;
	}
	cout << "Resultado: incorrecto" << endl;
	return 0;
}

int pregunta4()
{
	cout << "----Pregunta 4----" << endl;
	string error1;
	CentroLogistico c("LogiRed");
	try {
		c.registrarPaquete(new PaqueteEstandar(1, 10, "La Paz"));
		c.registrarPaquete(new PaqueteFragil(2, 20, "Santa Cruz"));
		c.registrarPaquete(new PaqueteRefrigerado(3, 30, "Oruro"));
		c.registrarPaquete(new PaqueteFragil(4, 40, "Potosi"));

		c.registrarVehiculo(new Furgoneta("F1", 500));
		c.registrarVehiculo(new Camion("C1", 5000));

		c.asignarPaquete(1, "F1"); // 10kg F1
		c.asignarPaquete(2, "C1"); // 20kg C1
		c.asignarPaquete(3, "F1"); // 30kg F1 (Total F1: 40kg)
		c.asignarPaquete(4, "C1"); // 40kg C1 (Total C1: 60kg)
	}
	catch (exception& e) { error1 = e.what(); }

	string mayor = c.vehiculoMasPesado();
	int totalFragiles = c.contarPaquetes<PaqueteFragil>();

	cout << "Mayor: " << mayor << " | Fragiles: " << totalFragiles << endl;
	cout << error1 << endl;
	if (error1 == "" && mayor == "C1" && totalFragiles == 2)
	{
		cout << "Resultado: correcto" << endl;
		return 30;
	}
	cout << "Resultado: incorrecto" << endl;
	return 0;
}

int main()
{
	int nota = pregunta1() + pregunta2() +pregunta3() + pregunta4();
	cout << endl;
	cout << "====================" << endl;
	cout << "===> NOTA: " << nota << "/100" << endl;
	cout << "====================" << endl;
	system("pause");
	return 0;
}