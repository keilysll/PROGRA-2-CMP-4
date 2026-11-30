#pragma once
#include "Usuario.h"
class Docente :
    public Usuario
{
public:
    Docente(string id, string nombre);
    ~Docente();
    string toJson();
};

