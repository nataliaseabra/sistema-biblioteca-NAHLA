#ifndef TELAUSUARIO_HPP
#define TELAUSUARIO_HPP

#include "FuncoesUteis.hpp"
#include "Acervo_Pessoas.hpp"
#include "Acervo_Livro.hpp"

class TelaUsuario{
    private:
        static bool exibir;

        //Dropdown (Seleção conta)
        //Menu
        //Menu//Acervo
        static char textoBusca[128] ;
        static bool editandoBusca;


        public:
        static void drawTelaUsuario(Telas* telaAtual, Acervo_Livro& acervoLivro, Acervo_Pessoas& acervoPessoas);

        static void desenharInicio(Telas* telaAtual);
        static void desenharAcervo(Telas* telaAtual, Acervo_Livro& acervoLivro);
        static void desenharConteudoUsuario(Telas* telaAtual, Acervo_Livro acervoLivro, Acervo_Pessoas acervoPessoas);
};
#endif