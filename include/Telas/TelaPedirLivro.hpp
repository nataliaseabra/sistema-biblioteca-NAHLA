#ifndef PEDIR_LIVRO_H
#define PEDIR_LIVRO_H

#include "FuncoesUteis.hpp"
// #include <memory>
#include "Funcionario_Premium.hpp"
#include "Livro.hpp"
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
    static int quantidade_livro_pedido_no_acervo;

    static char titulo_digitado[100];
    static char autor_digitado[100];
    static char pais_digitado[50];
    static char editora_digitada[50];
    static char CDD_digitado[15];
    static char ISBN_digitado[15];
    static char ano_digitado[5]; 
    static char quantidade_digitada[5];
    static char preco_digitado[6]; 

    static bool mostrar_caixinha_confirmacao;
    static bool confirmou;
    static std::string mensagem_erro;
    static bool exibir_mensagem_erro;
    static double tempo_inicial;
    static bool pedido_realizado;
    static bool pedido_repetido;
   
    
    public:
    static void drawTelaPedirLivro(Telas *telaAtual, Funcionario_Premium* funcionario_logado);
    static void tentarSalvarPedido(Funcionario_Premium* funcionario_logado);
    static void temporizadorMensagens(double tempo_inicial, double tempo_exibir);
    // static bool is_pedido_ativo_repetido(Funcionario_Premium* funcionario_logado, std::string ISBN, std::string quantidade, std::string preco);
    static bool is_pedido_ativo_repetido(Funcionario_Premium* funcionario_logado);
    static void LimparCampos();
};

#endif