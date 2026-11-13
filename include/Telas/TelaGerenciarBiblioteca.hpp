#ifndef TELAGERENCIARBIBLIOTECA_HPP
#define TELAGERENCIARBIBLIOTECA_HPP
#include "Bibliotecario.hpp"
#include "FuncoesUteis.hpp"
#include "Acervo_Livro.hpp"
#include "Acervo_Pessoas.hpp"

class TelaGerenciarBiblioteca{
    private:
        static std::string mensagem_erro;
        static std::string mensagem; 
        static bool exibir_mensagem_erro;
        static bool exibir_mensagem; 
        static double tempo_inicial;
        static int opcao_botao; 

        static bool mostrar_caixinha_catalogar;
        static int id_pedido_selecionado;
        static std::string titulo_pedido_selecionado;
        static char capa_digitada[80];
        static char sinopse_digitada[500];
        static bool editando_sinopse;
        static bool editando_capa;
    
        static char isbn_digitado[14];
        static bool editando_isbn;
        static bool mostrar_caixinha_estoque;
        static std::string titulo_estoque;
        static int quantidade_estoque;

        static char id[3];
        static char login[11];
        static std::string nome;
        static bool editando_id;
        static bool editando_login;
        static bool mostrar_caixinha_usuario;
        static int id_usuario_encontrado;
        static std::string login_usuario_encontrado;
        static std::string nome_usuario_encontrado;

        static char isbn_remover[14];
        static char qtd_remover_digitada[5];
        static bool editando_isbn_remover;
        static bool editando_qtd_remover;
        static bool mostrar_caixinha_remover;
        static bool remover_completo; 
        static std::string titulo_remover;
        static int quantidade_remover;
        static int qtd_a_remover;


    public:
        static void drawTelaGerenciarBiblioteca(Telas* telaAtual, Bibliotecario* bibliotecario_logado, Acervo_Livro& acervoLivro, Acervo_Pessoas& acervoPessoas);
        static void desenhar_catalogar(Acervo_Livro& acervoLivro, Bibliotecario* bibliotecario_logado);
        static void desenhar_consultar_estoque(Acervo_Livro& acervolivro, Bibliotecario* bibliotecario_logado);
        static void desenhar_buscar_usuario(Bibliotecario* bibliotecario_logado, Acervo_Pessoas& acervoPessoas);
        static void tentar_catalogar(Acervo_Livro& acervoLivro, Bibliotecario* bibliotecario_logado);
        static void desenhar_remover(Acervo_Livro& acervoLivro);
        static void tentar_remover(Acervo_Livro& acervoLivro, Bibliotecario* bibliotecario_logado);
};

#endif