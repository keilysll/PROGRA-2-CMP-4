#pragma once
#include "Usuario.h"
class Estudiante :
    public Usuario
{
public:
    Estudiante(string id, string nombre);
    Estudiante(string id);
    ~Estudiante();
    string toJson();
};

