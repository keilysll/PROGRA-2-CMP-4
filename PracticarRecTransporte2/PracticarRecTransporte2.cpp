/*
Una empresa de transporte controla los paquetes actualmente cargados en sus vehiculos.
- Utilizar Lista<T> para vehiculos y paquetes, en orden de registro.
- Vehiculo (base): 
//Furgon(placa), capacidad 20 kg, solo paquetes normales;
  Camion(placa), capacidad 50 kg, admite ambos tipos.


- Paquete (base): PaqueteNormal(id,kg) cuesta 2 Bs/kg; PaqueteFragil(id,kg) 4 Bs/kg.
- cargar(paquete) valida en orden: peso positivo, id unico dentro del vehiculo,
  compatibilidad, capacidad disponible. Errores: "peso invalido en paquete <id>",
  "paquete <id> ya registrado", "<placa> no admite paquetes fragiles",
  "capacidad insuficiente <placa>". Un fallo no modifica nada.
- descargar(id) elimina el paquete, recuperando capacidad; si no existe:
  "paquete <id> no encontrado". Se puede reutilizar el id despues de descargar.
- Transportadora(nombre), operator+= registra vehiculos por placa unica,
  error "vehiculo <placa> ya registrado". cargar(placa,paquete) delega al vehiculo;
  placa desconocida: "vehiculo <placa> no encontrado".
- Reportes: totalKg(), valorCarga() (solo paquetes actualmente cargados),
  cantidadFragiles(), contar<T>() sobre vehiculos. Usar dynamic_cast para distinguir tipos.
- El atributo disponible representa kg libres, no kg ocupados.
*/
#include <iostream>
#include <string>
#include <exception>
#include <cstdlib>
#include "Transportadora.h"

using namespace std;

int pregunta1()
{
    cout << "----Pregunta 1----" << endl;
    cout<< "{\"placa\":\"F1\",\"tipo\":\"furgon\",\"disponible\":8,\"paquetes\":[{\"id\":1,\"tipo\":\"normal\",\"kg\":5,\"costo\":10},{\"id\":2,\"tipo\":\"normal\",\"kg\":7,\"costo\":14}]}" <<endl;
    string error1;
    Furgon v("F1");
    try {
        v.cargar(new PaqueteNormal(1, 5));
        v.cargar(new PaqueteNormal(2, 7));
    }
    catch (exception& e) {
        error1 = e.what();
    }
    string result = v.toJson();
    cout << result << endl;
    cout << error1 << endl;
    if (error1 == ""
        && result == "{\"placa\":\"F1\",\"tipo\":\"furgon\",\"disponible\":8,\"paquetes\":[{\"id\":1,\"tipo\":\"normal\",\"kg\":5,\"costo\":10},{\"id\":2,\"tipo\":\"normal\",\"kg\":7,\"costo\":14}]}")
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
    cout<< "{\"placa\":\"C1\",\"tipo\":\"camion\",\"disponible\":30,\"paquetes\":[{\"id\":1,\"tipo\":\"fragil\",\"kg\":8,\"costo\":32},{\"id\":2,\"tipo\":\"normal\",\"kg\":12,\"costo\":24}]}" <<endl;
    string error1;
    Camion v("C1");
    try {
        v.cargar(new PaqueteFragil(1, 8));
        v.cargar(new PaqueteNormal(2, 12));
    }
    catch (exception& e) {
        error1 = e.what();
    }
    string result = v.toJson();
    cout << result << endl;
    cout << error1 << endl;
    if (error1 == ""
        && result == "{\"placa\":\"C1\",\"tipo\":\"camion\",\"disponible\":30,\"paquetes\":[{\"id\":1,\"tipo\":\"fragil\",\"kg\":8,\"costo\":32},{\"id\":2,\"tipo\":\"normal\",\"kg\":12,\"costo\":24}]}")
    {
        cout << "Resultado: correcto" << endl;
        return 20;
    }
    cout << "Resultado: incorrecto" << endl;
    return 0;
}

int pregunta3()
{
    cout << "----Pregunta 3----" << endl;
    string error1, error2, error3, error4;
    Furgon v("F1");
    try {
        v.cargar(new PaqueteNormal(1, 15));
        v.cargar(new PaqueteNormal(2, 6));
    }
    catch (exception& e) {
        error1 = e.what();
    }
    try {
        v.cargar(new PaqueteFragil(3, 2));
    }
    catch (exception& e) {
        error2 = e.what();
    }
    try {
        v.cargar(new PaqueteNormal(4, 0));
    }
    catch (exception& e) {
        error3 = e.what();
    }
    try {
        v.cargar(new PaqueteNormal(1, 1));
    }
    catch (exception& e) {
        error4 = e.what();
    }
    string result = v.toJson();
    cout << result << endl;
    cout << error1 << endl;
    cout << error2 << endl;
    cout << error3 << endl;
    cout << error4 << endl;
    if (error1 == "capacidad insuficiente F1"
        && error2 == "F1 no admite paquetes fragiles"
        && error3 == "peso invalido en paquete 4"
        && error4 == "paquete 1 ya registrado"
        && result == "{\"placa\":\"F1\",\"tipo\":\"furgon\",\"disponible\":5,\"paquetes\":[{\"id\":1,\"tipo\":\"normal\",\"kg\":15,\"costo\":30}]}")
    {
        cout << "Resultado: correcto" << endl;
        return 20;
    }
    cout << "Resultado: incorrecto" << endl;
    return 0;
}

int pregunta4()
{
    cout << "----Pregunta 4----" << endl;
    cout<< "{\"placa\":\"C1\",\"tipo\":\"camion\",\"disponible\":15,\"paquetes\":[{\"id\":2,\"tipo\":\"fragil\",\"kg\":10,\"costo\":40},{\"id\":3,\"tipo\":\"fragil\",\"kg\":25,\"costo\":100}]}" <<endl;
    string error1, error2;
    Camion v("C1");
    try {
        v.cargar(new PaqueteNormal(1, 20));
        v.cargar(new PaqueteFragil(2, 10));
        v.descargar(1);
        v.cargar(new PaqueteFragil(3, 25));
    }
    catch (exception& e) {
        error1 = e.what();
    }
    try {
        v.descargar(1);
    }
    catch (exception& e) {
        error2 = e.what();
    }
    string result = v.toJson();
    cout << result << endl;
    cout << error1 << endl;
    cout << error2 << endl;
    if (error1 == ""
        && error2 == "paquete 1 no encontrado"
        && result == "{\"placa\":\"C1\",\"tipo\":\"camion\",\"disponible\":15,\"paquetes\":[{\"id\":2,\"tipo\":\"fragil\",\"kg\":10,\"costo\":40},{\"id\":3,\"tipo\":\"fragil\",\"kg\":25,\"costo\":100}]}")
    {
        cout << "Resultado: correcto" << endl;
        return 20;
    }
    cout << "Resultado: incorrecto" << endl;
    return 0;
}

int pregunta5()
{
    cout << "----Pregunta 5----" << endl;
    cout<< "{\"nombre\":\"Ruta\",\"vehiculos\":[{\"placa\":\"F1\",\"tipo\":\"furgon\",\"disponible\":10,\"paquetes\":[{\"id\":1,\"tipo\":\"normal\",\"kg\":10,\"costo\":20}]},{\"placa\":\"C1\",\"tipo\":\"camion\",\"disponible\":42,\"paquetes\":[{\"id\":2,\"tipo\":\"fragil\",\"kg\":5,\"costo\":20},{\"id\":3,\"tipo\":\"normal\",\"kg\":3,\"costo\":6}]}]}" <<endl;
    string error1, error2;
    Transportadora t("Ruta");
    int kg = -1, total = -1, fragiles = -1, camiones = -1;
    try {
        t += new Furgon("F1");
        t += new Camion("C1");
        t += new Furgon("F1");
    }
    catch (exception& e) {
        error1 = e.what();
    }
    try {
        t.cargar("F1", new PaqueteNormal(1, 10));
        t.cargar("C1", new PaqueteFragil(2, 5));
        t.cargar("C1", new PaqueteNormal(3, 3));
        kg = t.totalKg();
        total = t.valorCarga();
        fragiles = t.cantidadFragiles();
        camiones = t.contar<Camion>();
    }
    catch (exception& e) {
        error2 = e.what();
    }
    string result = t.toJson();
    cout << result << endl;
    cout << error1 << endl;
    cout << error2 << endl;
    if (error1 == "vehiculo F1 ya registrado"
        && error2 == ""
        && result == "{\"nombre\":\"Ruta\",\"vehiculos\":[{\"placa\":\"F1\",\"tipo\":\"furgon\",\"disponible\":10,\"paquetes\":[{\"id\":1,\"tipo\":\"normal\",\"kg\":10,\"costo\":20}]},{\"placa\":\"C1\",\"tipo\":\"camion\",\"disponible\":42,\"paquetes\":[{\"id\":2,\"tipo\":\"fragil\",\"kg\":5,\"costo\":20},{\"id\":3,\"tipo\":\"normal\",\"kg\":3,\"costo\":6}]}]}"
        && kg == 18 && total == 46 && fragiles == 1 && camiones == 1)
    {
        cout << "Resultado: correcto" << endl;
        return 20;
    }
    cout << "Resultado: incorrecto" << endl;
    return 0;
}

int main()
{
    int nota = pregunta1() + pregunta2() + pregunta3() + pregunta4()+pregunta5();
    cout << endl;
    cout << "====================" << endl;
    cout << "===> NOTA: " << nota << "/100" << endl;
    cout << "====================" << endl;
    system("pause");
    return 0;
}