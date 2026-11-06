#ifndef PEDIR_LIVRO_H
#define PEDIR_LIVRO_H

#include "FuncoesUteis.hpp"
// #include <memory>
#include "Funcionario_Premium.hpp"
//na tela do professor vai ter q converter o usuario logad p rofessor p usar as funcoes do professor nela, ent aq 
//eu posso so receber um funcionario premium ;)
class TelaPedirLivro{
    private:
    static int ano;
    static int qtd_total_exemplares; //isso tenho q bus
    static double preco;
    static int quantidade_pedida;
    //checar no acervo e ver se o livro ja existe e se existir eu iria informar q ja tem tantos exemplares, deseja prosseguir 
    //c  o pedido? ;)
    static bool editando_titulo;
    static bool editando_autor;
    static bool editando_pais;
    static bool editando_editora;
    static bool editando_CDD;
    static bool editando_ISBN;
    static bool editando_livro;
    static bool editando_preco;
    static bool editando_quantidade;
    static bool editando_ano;
    static int id_pedido; //acho q vou precisar qnd chamar o solicitar compra la

    static char titulo_digitado[100];
    static char autor_digitado[100];
    static char pais_digitado[50];
    static char editora_digitada[50];
    static char CDD_digitado[15];
    static char ISBN_digitado[15];
    static char ano_digitado[4]; 
    static char quantidade_digitada[4];
    static char preco_digitado[6]; 

    static bool mostrar_modal;
    static std::string mensagem_erro;
    
    public:
    static void drawTelaPedirLivro(Telas *telaAtual, Funcionario_Premium* funcionario_logado);
};

#endif