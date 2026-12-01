#pragma once
#include "Usuario.h"
class UsuarioPlus :
    public Usuario
{
public:
    UsuarioPlus(string nombre, int saldo);
    ~UsuarioPlus();
    string toJson();
    bool puedePremium();
    int calcularCosto(Sala* sala, int personas);

};

