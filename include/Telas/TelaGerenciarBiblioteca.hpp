#include "Bibliotecario.hpp"
#include "FuncoesUteis.hpp"
#include "Acervo_Livro.hpp"

class TelaGerenciarBiblioteca{
    private:
        static std::string mensagem_erro;
        static std::string mensagem;
        static bool exibir_mensagem_erro;
      
        static char id[3];
        static char login[10]; //acho q maior q tem e matricula, talvez 10 ent?
        static char capa_digitada[80];
        static char sinopse_digitada[500];
        static bool editando_sinopse;
        static bool editando_capa;
        static bool clicou_catalogar;
        static bool mostrar_caixinha;
        
        static int opcao_botao;
        static double tempo_inicial;
        // static bool clicou_catalogar;
        // static bool clicou_concluir;
        // static bool clicou_buscar_usuario;
        // static bool clicou_consultar_estoque;

        //p catalogar ;-;
        // static int ano;
        // static int quantidade_exemplares; 
        // static double preco;
        // static int quantidade_pedida;
        // static bool editando_titulo;
        // static bool editando_autor;
        // static bool editando_pais;
        // static bool editando_editora;
        // static bool editando_CDD;
        // static bool editando_ISBN;
        // static bool editando_livro;
        // static bool editando_preco;
        // static bool editando_quantidade;
        // static bool editando_ano;
        
        // // static int id_pedido; //acho q vou precisar qnd chamar o solicitar compra la
        // // static int quantidade_livro_pedido_no_acervo;
        // static char titulo_digitado[100];
        // static char autor_digitado[100];
        // static char pais_digitado[50];
        // static char editora_digitada[50];
        // static char CDD_digitado[15];
        // static char ISBN_digitado[15];
        // static char ano_digitado[5]; 
        // static char quantidade_exemplares_digitada[5];
        // static char preco_digitado[6]; 
        // static char sinopse_digitada[500];
        // static char capa_digitada[80];
        // static bool mostrar_caixinha_confirmacao;
        // static bool confirmou;
        // static double tempo_inicial;
        // static bool pedido_realizado;
       

    public:
        static void drawTelaGerenciarBiblioteca(Telas* telaAtual, Bibliotecario* bibliotecario_logado, Acervo_Livro& acervoLivro, Acervo_Pessoas& acervoPessoas);
        static void desenhar_catalogar(Acervo_Livro& acervoLivro, Bibliotecario* bibliotecario_logado);
        static void desenhar_concluir();
        static void desenhar_consultar_estoque(Acervo_Livro& acervolivro, Bibliotecario* bibliotecario_logado);
        static void desenhar_buscar_usuario(Bibliotecario* bibliotecario_logado, Acervo_Pessoas& acervoPessoas, int id, std::string login);
        static void tentar_catalogar(Acervo_Livro& acervoLivro, Bibliotecario* bibliotecario_logado);
};