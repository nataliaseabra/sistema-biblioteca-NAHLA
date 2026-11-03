#ifndef TELAUSUARIO_HPP
#define TELAUSUARIO_HPP

#include "FuncoesUteis.hpp"
#include "Acervo_Pessoas.hpp"
#include "Acervo_Livro.hpp"

class TelaUsuario{
    private:
        static bool exibir;
    public:
    static void drawTelaUsuario(Telas* telaAtual, Acervo_Livro& acervoLivro, Acervo_Pessoas& acervoPessoas); 

};
#endif