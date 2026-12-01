/*
Un centro de estudio alquila salas por sesiones independientes; no se controla horario
ni ocupacion simultanea. Cada reserva se cobra segun el numero de personas.
- Reutilizar Lista<T> como base para Repositorio<T> (un parametro de plantilla).
  Almacena T* en orden de llegada, es propietario de los elementos; getClave() devuelve string.
  agregar(T*) rechaza claves repetidas, liberando el nuevo objeto: "clave duplicada: <clave>".
  buscar(clave) lanza "clave no encontrada: <clave>"; 
  obtener(posicion) usa base 0;
  size(), toJson(), limpiar(). Para posiciones invalidas lanzar "posicion invalida".


- CatalogoSalas Singleton: getInst(), limpiar(), registrar(sala), buscar(codigo).
  SalaNormal(codigo,capacidad) cuesta 5 Bs/persona, SalaPremium cuesta 10 Bs/persona.
  costo(personas) en Sala devuelve costo sin descuento; la clave es el codigo.
- Usuario (base): UsuarioBasico(nombre,saldo), solo salas normales;
  UsuarioPlus(nombre,saldo), ambas salas con 20% de descuento (precio por persona 4 u 8 Bs).

  La clave es el nombre. reservar(id,codigo,personas) valida en orden: cantidad positiva,
  existencia de sala, permiso, capacidad por reserva, id unico entre reservas activas, saldo.
  Errores: "cantidad invalida en reserva <id>", "<nombre> no puede reservar salas premium",
  "capacidad excedida en reserva <id>", "reserva <id> ya registrada",
  "saldo insuficiente <nombre> en reserva <id>". En exito descuenta saldo y registra reserva.
  cancelar(id) elimina reserva y devuelve su costo exacto, si falta: "reserva <id> no encontrada".
  Un error no altera nada. Las reservas no son propietarias de las salas del catalogo.
- Centro(nombre) usa Repositorio<Usuario>; operator+=, reservar(nombre,id,codigo,personas),
  cancelar(nombre,id). Los errores de claves se propagan desde Repositorio.
- Reportes: totalFacturado() (costo de reservas activas), personasReservadas(),
  reservasPremium() y contar<T>() sobre usuarios. Usar dynamic_cast para identificar tipos.
- Cada reserva es independiente; la capacidad de la sala no se modifica al reservar.
*/
#include <iostream>
#include <string>
#include <exception>
#include <cstdlib>
#include "Centro.h"
using namespace std;
#include"Repositorio.h"
#include"Sala.h"
#include"SalaNormal.h"
#include"SalaPremium.h"
#include"CatalogoSalas.h"
#include"Usuario.h"
#include"UsuarioBasico.h"
#include"UsuarioPlus.h"

int pregunta1()
{
    cout << "----Pregunta 1----" << endl;
    cout<< "[{\"codigo\":\"S1\",\"tipo\":\"normal\",\"capacidad\":4},{\"codigo\":\"S2\",\"tipo\":\"premium\",\"capacidad\":6},{\"codigo\":\"S3\",\"tipo\":\"normal\",\"capacidad\":2}] 30 3" <<endl;
    string error1, error2;
    Repositorio<Sala> r;
    try {
        r.agregar(new SalaNormal("S1", 4));
        r.agregar(new SalaPremium("S2", 6));
        r.agregar(new SalaNormal("S3", 2));
        r.agregar(new SalaPremium("S1", 9));
    }
    catch (exception& e) {
        error1 = e.what();
    }
    try {
        r.buscar("S9");
    }
    catch (exception& e) {
        error2 = e.what();
    }
    string result = r.toJson() + " " + to_string(r.obtener(1)->costo(3)) + " " + to_string(r.size());
    cout << result << endl;
    cout << error1 << endl;
    cout << error2 << endl;
    if (error1 == "clave duplicada: S1"
        && error2 == "clave no encontrada: S9"
        && result == "[{\"codigo\":\"S1\",\"tipo\":\"normal\",\"capacidad\":4},{\"codigo\":\"S2\",\"tipo\":\"premium\",\"capacidad\":6},{\"codigo\":\"S3\",\"tipo\":\"normal\",\"capacidad\":2}] 30 3")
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
    cout<< "{\"nombre\":\"ana\",\"tipo\":\"basico\",\"saldo\":5,\"reservas\":[{\"id\":1,\"sala\":\"S1\",\"personas\":3,\"costo\":15},{\"id\":2,\"sala\":\"S3\",\"personas\":2,\"costo\":10}]}" <<endl;
    string error1;
    UsuarioBasico u("ana", 30);
    try {
        CatalogoSalas::getInst().limpiar();
        CatalogoSalas::getInst().registrar(new SalaNormal("S1", 4)); //5 15
        CatalogoSalas::getInst().registrar(new SalaPremium("S2", 6));//10 10
        CatalogoSalas::getInst().registrar(new SalaNormal("S3", 2)); //5 10
        u.reservar(1, "S1", 3);
        u.reservar(2, "S3", 2);
        u.reservar(3, "S2", 1);
    }
    catch (exception& e) {
        error1 = e.what();
    }
    string result = u.toJson();
    cout << result << endl;
    cout << error1 << endl;
    if (error1 == "ana no puede reservar salas premium"
        && result == "{\"nombre\":\"ana\",\"tipo\":\"basico\",\"saldo\":5,\"reservas\":[{\"id\":1,\"sala\":\"S1\",\"personas\":3,\"costo\":15},{\"id\":2,\"sala\":\"S3\",\"personas\":2,\"costo\":10}]}")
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
    cout<< "{\"nombre\":\"luis\",\"tipo\":\"plus\",\"saldo\":6,\"reservas\":[{\"id\":1,\"sala\":\"S2\",\"personas\":3,\"costo\":24}]}" << endl;
    string error1, error2, error3, error4;
    UsuarioPlus u("luis", 30);
    try {
        CatalogoSalas::getInst().limpiar();
        CatalogoSalas::getInst().registrar(new SalaNormal("S1", 4));
        CatalogoSalas::getInst().registrar(new SalaPremium("S2", 6));
        CatalogoSalas::getInst().registrar(new SalaNormal("S3", 2));
        u.reservar(1, "S2", 3);
        u.reservar(2, "S1", 5);
    }
    catch (exception& e) {
        error1 = e.what();
    }
    try {
        u.reservar(3, "S9", 1);
    }
    catch (exception& e) {
        error2 = e.what();
    }
    try {
        u.reservar(4, "S2", 1);
    }
    catch (exception& e) {
        error3 = e.what();
    }
    try {
        u.reservar(5, "S1", 0);
    }
    catch (exception& e) {
        error4 = e.what();
    }
    string result = u.toJson();
    cout << result << endl;
    cout << error1 << endl;
    cout << error2 << endl;
    cout << error3 << endl;
    cout << error4 << endl;
    if (error1 == "capacidad excedida en reserva 2"
        && error2 == "clave no encontrada: S9"
        && error3 == "saldo insuficiente luis en reserva 4"
        && error4 == "cantidad invalida en reserva 5"
        && result == "{\"nombre\":\"luis\",\"tipo\":\"plus\",\"saldo\":6,\"reservas\":[{\"id\":1,\"sala\":\"S2\",\"personas\":3,\"costo\":24}]}")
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
    cout<< "{\"nombre\":\"rosa\",\"tipo\":\"plus\",\"saldo\":18,\"reservas\":[{\"id\":2,\"sala\":\"S1\",\"personas\":2,\"costo\":8},{\"id\":3,\"sala\":\"S2\",\"personas\":3,\"costo\":24}]}" <<endl;
    string error1, error2;
    UsuarioPlus u("rosa", 50);
    try {
        CatalogoSalas::getInst().limpiar();
        CatalogoSalas::getInst().registrar(new SalaNormal("S1", 4));
        CatalogoSalas::getInst().registrar(new SalaPremium("S2", 6));
        CatalogoSalas::getInst().registrar(new SalaNormal("S3", 2));
        u.reservar(1, "S2", 4);
        u.reservar(2, "S1", 2);
        u.cancelar(1);
        u.reservar(3, "S2", 3);
    }
    catch (exception& e) {
        error1 = e.what();
    }
    try {
        u.cancelar(1);
    }
    catch (exception& e) {
        error2 = e.what();
    }
    string result = u.toJson();
    cout << result << endl;
    cout << error1 << endl;
    cout << error2 << endl;
    if (error1 == ""
        && error2 == "reserva 1 no encontrada"
        && result == "{\"nombre\":\"rosa\",\"tipo\":\"plus\",\"saldo\":18,\"reservas\":[{\"id\":2,\"sala\":\"S1\",\"personas\":2,\"costo\":8},{\"id\":3,\"sala\":\"S2\",\"personas\":3,\"costo\":24}]}")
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
    string error1, error2;
    Centro c("Focus");
    int total = -1, personas = -1, basicos = -1, plus = -1, premium = -1;
    try {
        CatalogoSalas::getInst().limpiar();
        CatalogoSalas::getInst().registrar(new SalaNormal("S1", 4));
        CatalogoSalas::getInst().registrar(new SalaPremium("S2", 6));
        CatalogoSalas::getInst().registrar(new SalaNormal("S3", 2));
        c += new UsuarioBasico("ana", 50);
        c += new UsuarioPlus("luis", 100);
        c += new UsuarioPlus("ana", 20);
    }
    catch (exception& e) {
        error1 = e.what();
    }
    try {
        c.reservar("ana", 1, "S1", 4);
        c.reservar("luis", 2, "S2", 5);
        c.reservar("luis", 3, "S3", 2);
        c.cancelar("luis", 3);
        total = c.totalFacturado();
        personas = c.personasReservadas();
        basicos = c.contar<UsuarioBasico>();
        plus = c.contar<UsuarioPlus>();
        premium = c.reservasPremium();
    }
    catch (exception& e) {
        error2 = e.what();
    }
    string result = c.toJson();
    cout << result << endl;
    cout << error1 << endl;
    cout << error2 << endl;
    if (error1 == "clave duplicada: ana"
        && error2 == ""
        && result == "{\"nombre\":\"Focus\",\"usuarios\":[{\"nombre\":\"ana\",\"tipo\":\"basico\",\"saldo\":30,\"reservas\":[{\"id\":1,\"sala\":\"S1\",\"personas\":4,\"costo\":20}]},{\"nombre\":\"luis\",\"tipo\":\"plus\",\"saldo\":60,\"reservas\":[{\"id\":2,\"sala\":\"S2\",\"personas\":5,\"costo\":40}]}]}"
        && total == 60 && personas == 9 && basicos == 1 && plus == 1 && premium == 1)
    {
        cout << "Resultado: correcto" << endl;
        return 20;
    }
    cout << "Resultado: incorrecto" << endl;
    return 0;
}
int main()
{
    int nota = pregunta1() + pregunta2() + pregunta3() + pregunta4() +pregunta5();
    cout << endl;
    cout << "====================" << endl;
    cout << "===> NOTA: " << nota << "/100" << endl;
    cout << "====================" << endl;
    system("pause");
    return 0;
}