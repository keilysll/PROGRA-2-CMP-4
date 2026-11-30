#pragma once
#include "Material.h"
class Libro :
    public Material
{
private:
    string autor;

public:
    Libro(string codigo, string titulo,string autor);
    Libro(string codigo);
    ~Libro();
    string getAutor();
    string toJson();
    int LimiteMax();
    void setEstado(bool estado);
  
};

