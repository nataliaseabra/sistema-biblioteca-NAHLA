#ifndef TELABIBLIOTECARIO_HPP
#define TELABIBLIOTECARIO_HPP
#include "FuncoesUteis.hpp"
#include "Bibliotecario.hpp"

class TelaBibliotecario{
    private:
    static bool exibir_mensagem_erro;
    static std::string mensagem_erro;
    public:
    static void desenharConteudoBibliotecario(Telas* telaAtual, Bibliotecario* bibliotecario_logado, Acervo_Livro& acervoLivro, Acervo_Pessoas& acervoPessoas);
    static void drawTelaBibliotecario(Telas* telaAtual, Bibliotecario* bibliotecario_logado, Acervo_Livro& acervoLivro, Acervo_Pessoas& acervoPessoas);
};

#endif