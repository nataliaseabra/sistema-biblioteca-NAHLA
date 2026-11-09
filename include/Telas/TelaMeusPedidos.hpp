#ifndef TELA_MEUS_PEDIDOS_HPP
#define TELA_MEUS_PEDIDOS_HPP

#include "FuncoesUteis.hpp"
#include "Usuario.hpp"

class TelaMeusPedidos {
public:
    static void drawTelaMeusPedidos(Telas* telaAtual, Usuario* usuario_logado);
};

#endif