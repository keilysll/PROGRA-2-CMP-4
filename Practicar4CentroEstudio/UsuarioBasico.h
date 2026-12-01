#pragma once
#include "Usuario.h"
class UsuarioBasico :
    public Usuario
{
public:
    UsuarioBasico(string nombre, int saldo);
    ~UsuarioBasico();
    string toJson();
    bool puedePremium();
    int calcularCosto(Sala* sala, int personas);
};

