#pragma once
#include "Pedido.h"
class PedidoBebida :
    public Pedido
{
public:
    PedidoBebida(int id,int cantidad);
    ~PedidoBebida();
    string toJson();
};

