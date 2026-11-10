#ifndef TELAUSUARIO_HPP
#define TELAUSUARIO_HPP

#include "FuncoesUteis.hpp"
#include "Acervo_Pessoas.hpp"
#include "Acervo_Livro.hpp"
#include <vector>

class TelaUsuario{
    private:
        static bool exibir;

        //Dropdown (Seleção conta)
        //Menu
        //Menu//Acervo
        static char textoBusca[128] ;
        static bool editandoBusca;
        static char ISBNdigitado[14];
        static bool ISBNIncorreto;
        static bool MensagemISBNincorreto;
        static bool MensagemEmprestimoLivro;
        static double tempoInicial;
        static std::string IsbnPesquisado;
        static int contlivros;
        static bool carregafor;
        static int i;
        static bool buscafoieditada;
        static std::vector<const Livro*> livrosExibidos;
        static std::vector<Texture2D> capasExibidas; 
        static bool abrirOutraTela;
        static const Livro* livroselecionado;
        static Texture2D capa;
        static Texture2D capaselecionada;
        static bool exibircapaselecionada;
        static bool EmprestimoSolicitado;

        public:
        static bool getabrirOutraTela();
        static void drawTelaUsuario(Telas* telaAtual, Acervo_Livro& acervoLivro);

        static void desenharInicio(Telas* telaAtual);
        static void desenharAcervo(Telas* telaAtual, Acervo_Livro& acervoLivro);
        static void desenharConteudoUsuario(Telas* telaAtual, Acervo_Livro acervoLivro);
        static bool validarISBN();
        static void exibirLivroSelecionado(const Livro* livroselecionado);
};
#endif