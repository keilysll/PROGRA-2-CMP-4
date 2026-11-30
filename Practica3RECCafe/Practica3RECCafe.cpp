/*
Una cafeteria universitaria administra pedidos pagados con cupones y saldo.
- Usar Lista<T>. Clientes por nombre ascendente, cupones y pedidos en orden de registro.

- Cliente(nombre,saldo). Cupon (base): CuponBebida(unidades), CuponGeneral(unidades).
  CuponBebida solo cubre bebidas; CuponGeneral cubre comida o bebida.
- Pedido (base): PedidoBebida(id,cantidad) cuesta 5 Bs/unidad;
  PedidoComida(id,cantidad) cuesta 12 Bs/unidad.
- comprar(pedido): validar cantidad positiva ("cantidad invalida en pedido <id>").
  Aplicar cupones compatibles en orden de registro; pueden cubrir una parte del pedido.

  El resto se cobra del saldo; si no alcanza, no cambiar cupones, saldo ni pedidos
  ("saldo insuficiente <nombre> en pedido <id>"). Los cupones agotados permanecen.
- Cafeteria(nombre), operator+= registra clientes sin repetir nombre:
  "cliente <nombre> ya registrado". registrarCupon(nombre,cupon), comprar(nombre,pedido).
  Cliente desconocido: "cliente <nombre> no encontrado".
- Reportes: totalFacturado() suma el costo realmente pagado; cantidadPedidosComida()
  cuenta pedidos, no unidades (dynamic_cast); clienteMayorConsumo() compara cantidad
  total de unidades adquiridas, incluidas las cubiertas por cupones (empate: primero
  por nombre; sin clientes, cadena vacia). Todos los montos son enteros.
*/
#include <iostream>
#include <string>
#include <exception>
#include <cstdlib>
#include "Cafeteria.h"
#include"Cliente.h"
using namespace std;
int pregunta1()
{
    cout << "----Pregunta 1----" << endl;
    cout<< "{\"nombre\":\"ana\",\"saldo\":30,\"cupones\":[{\"tipo\":\"bebida\",\"unidades\":0}],\"pedidos\":[{\"id\":1,\"tipo\":\"bebida\",\"cantidad\":2,\"costo\":0},{\"id\":2,\"tipo\":\"bebida\",\"cantidad\":3,\"costo\":10}]}" <<endl;
    string error1;
    Cliente c("ana", 40);
    try {
        c.getCupones().registrar(new CuponBebida(3));
        c.comprar(new PedidoBebida(1, 2));
        c.comprar(new PedidoBebida(2, 3));
    }
    catch (exception& e) {
        error1 = e.what();
    }
    string result = c.toJson();
    cout << result << endl;
    cout << error1 << endl;
    if (error1 == ""
        && result == "{\"nombre\":\"ana\",\"saldo\":30,\"cupones\":[{\"tipo\":\"bebida\",\"unidades\":0}],\"pedidos\":[{\"id\":1,\"tipo\":\"bebida\",\"cantidad\":2,\"costo\":0},{\"id\":2,\"tipo\":\"bebida\",\"cantidad\":3,\"costo\":10}]}")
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
    cout<< "{\"nombre\":\"luis\",\"saldo\":33,\"cupones\":[{\"tipo\":\"bebida\",\"unidades\":0},{\"tipo\":\"general\",\"unidades\":0}],\"pedidos\":[{\"id\":1,\"tipo\":\"comida\",\"cantidad\":4,\"costo\":12},{\"id\":2,\"tipo\":\"bebida\",\"cantidad\":5,\"costo\":5}]}" <<endl;
    string error1;
    Cliente c("luis", 50);
    try {
        c.getCupones().registrar(new CuponBebida(4));
        c.getCupones().registrar(new CuponGeneral(3));
        c.comprar(new PedidoComida(1, 4));
        c.comprar(new PedidoBebida(2, 5));
    }
    catch (exception& e) {
        error1 = e.what();
    }
    string result = c.toJson();
    cout << result << endl;
    cout << error1 << endl;
    if (error1 == ""
        && result == "{\"nombre\":\"luis\",\"saldo\":33,\"cupones\":[{\"tipo\":\"bebida\",\"unidades\":0},{\"tipo\":\"general\",\"unidades\":0}],\"pedidos\":[{\"id\":1,\"tipo\":\"comida\",\"cantidad\":4,\"costo\":12},{\"id\":2,\"tipo\":\"bebida\",\"cantidad\":5,\"costo\":5}]}")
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
    string error1, error2, error3;
    Cliente c("rosa", 8);
    try {
        c.getCupones().registrar(new CuponGeneral(2));
        c.comprar(new PedidoComida(1, 3));
    }
    catch (exception& e) {
        error1 = e.what();
    }
    try {
        c.comprar(new PedidoBebida(2, 0));
    }
    catch (exception& e) {
        error2 = e.what();
    }
    try {
        c.comprar(new PedidoBebida(3, 3));
    }
    catch (exception& e) {
        error3 = e.what();
    }
    string result = c.toJson();
    cout << result << endl;
    cout << error1 << endl;
    cout << error2 << endl;
    cout << error3 << endl;
    if (error1 == "saldo insuficiente rosa en pedido 1"
        && error2 == "cantidad invalida en pedido 2"
        && error3 == ""
        && result == "{\"nombre\":\"rosa\",\"saldo\":3,\"cupones\":[{\"tipo\":\"general\",\"unidades\":0}],\"pedidos\":[{\"id\":3,\"tipo\":\"bebida\",\"cantidad\":3,\"costo\":5}]}")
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
    cout<< "{\"nombre\":\"Campus\",\"clientes\":[{\"nombre\":\"ana\",\"saldo\":10,\"cupones\":[],\"pedidos\":[{\"id\":2,\"tipo\":\"bebida\",\"cantidad\":4,\"costo\":20}]},{\"nombre\":\"rosa\",\"saldo\":13,\"cupones\":[{\"tipo\":\"general\",\"unidades\":0}],\"pedidos\":[{\"id\":1,\"tipo\":\"comida\",\"cantidad\":2,\"costo\":12}]}]}" <<endl;
    string error1, error2;
    Cafeteria c("Campus");
    try {
        c += new Cliente("rosa", 25);
        c += new Cliente("ana", 30);
        c += new Cliente("ana", 20);
    }
    catch (exception& e) {
        error1 = e.what();
    }
    try {
        c.registrarCupon("rosa", new CuponGeneral(1));
        c.comprar("rosa", new PedidoComida(1, 2));
        c.comprar("ana", new PedidoBebida(2, 4));
        c.comprar("luis", new PedidoBebida(3, 1));
    }
    catch (exception& e) {
        error2 = e.what();
    }
    string result = c.toJson();
    cout << result << endl;
    cout << error1 << endl;
    cout << error2 << endl;
    if (error1 == "cliente ana ya registrado"
        && error2 == "cliente luis no encontrado"
        && result == "{\"nombre\":\"Campus\",\"clientes\":[{\"nombre\":\"ana\",\"saldo\":10,\"cupones\":[],\"pedidos\":[{\"id\":2,\"tipo\":\"bebida\",\"cantidad\":4,\"costo\":20}]},{\"nombre\":\"rosa\",\"saldo\":13,\"cupones\":[{\"tipo\":\"general\",\"unidades\":0}],\"pedidos\":[{\"id\":1,\"tipo\":\"comida\",\"cantidad\":2,\"costo\":12}]}]}")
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
    string error1;
    Cafeteria c("Campus");
    int total = -1, comidas = -1;
    string mayor;
    try {
        c += new Cliente("ana", 100);
        c += new Cliente("luis", 100);
        c.registrarCupon("ana", new CuponGeneral(2));
        c.comprar("ana", new PedidoComida(1, 3));
        c.comprar("ana", new PedidoBebida(2, 2));
        c.comprar("luis", new PedidoComida(3, 4));
        total = c.totalFacturado();
        comidas = c.cantidadPedidosComida();
        mayor = c.clienteMayorConsumo();
    }
    catch (exception& e) {
        error1 = e.what();
    }
    string result = c.toJson();
    cout << result << endl;
    cout << error1 << endl;
    if (error1 == ""
        && result == "{\"nombre\":\"Campus\",\"clientes\":[{\"nombre\":\"ana\",\"saldo\":78,\"cupones\":[{\"tipo\":\"general\",\"unidades\":0}],\"pedidos\":[{\"id\":1,\"tipo\":\"comida\",\"cantidad\":3,\"costo\":12},{\"id\":2,\"tipo\":\"bebida\",\"cantidad\":2,\"costo\":10}]},{\"nombre\":\"luis\",\"saldo\":52,\"cupones\":[],\"pedidos\":[{\"id\":3,\"tipo\":\"comida\",\"cantidad\":4,\"costo\":48}]}]}"
        && total == 70 && comidas == 2 && mayor == "ana")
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