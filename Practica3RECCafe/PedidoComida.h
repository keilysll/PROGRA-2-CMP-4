#pragma once
#include "Pedido.h"
class PedidoComida :
    public Pedido
{
public:
    PedidoComida(int id, int cantidad);
    ~PedidoComida();
    string toJson();
};

