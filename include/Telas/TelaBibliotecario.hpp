#ifndef TELABIBLIOTECARIO_HPP
#define TELABIBLIOTECARIO_HPP
#include "FuncoesUteis.hpp"
#include "Bibliotecario.hpp"

class TelaBibliotecario{
    private:
    static std::string mensagem_erro;
    public:
    static void drawTelaBibliotecario(Telas* telaAtual, Bibliotecario* bibliotecario_logado);
};

#endif