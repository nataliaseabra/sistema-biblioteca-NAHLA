#include "../../include/Telas/TelaPedirLivro.hpp"
#include "raygui.h"
#include "raylib.h"
#include "Validador.hpp"
#include <string>

int TelaPedirLivro::ano = 0;
int TelaPedirLivro::qtd_total_exemplares = 0;
double TelaPedirLivro::preco = 0;
int TelaPedirLivro::quantidade_pedida = 0;
bool TelaPedirLivro::editando_titulo = false;
bool TelaPedirLivro::editando_autor = false;
bool TelaPedirLivro::editando_pais = false;
bool TelaPedirLivro::editando_editora = false;
bool TelaPedirLivro::editando_CDD = false;
bool TelaPedirLivro::editando_ISBN = false;
bool TelaPedirLivro::editando_livro = false;
bool TelaPedirLivro::editando_quantidade = false;
bool TelaPedirLivro::editando_ano = false;
bool TelaPedirLivro::editando_preco = false;
int TelaPedirLivro::id_pedido = 0; 
char TelaPedirLivro::titulo_digitado[100] = "";
char TelaPedirLivro::autor_digitado[100] = "";
char TelaPedirLivro::pais_digitado[50] = "";
char TelaPedirLivro::editora_digitada[50] = "";
char TelaPedirLivro::CDD_digitado[15] = "";
char TelaPedirLivro::ISBN_digitado[15] = "";
char TelaPedirLivro::ano_digitado[4] = ""; 
char TelaPedirLivro::quantidade_digitada[4] = "";
char TelaPedirLivro::preco_digitado[6] = ""; 
std::string TelaPedirLivro::mensagem_erro = "";
bool TelaPedirLivro::mostrar_modal = false;

void TelaPedirLivro::drawTelaPedirLivro(Telas* telaAtual, Funcionario_Premium* funcionario_logado){
    //o q vai escrever, x, y, tamanho fonte em pixels, cor 
    DrawText("Solicitar compra de um livro", ajustarx(MeasureText("Solicitar compra de um livro", 30)), 20, 30, DARKBLUE); 
    //n sei se quer q deixa darkblue ou 
        //ent preto, talvez??
    DrawText("Preço do livro:", 50, 110, 20, DARKGRAY);
    // rectangle(x, y, largura, altura)
    if(GuiTextBox((Rectangle){200, 100, 400, 35}, preco_digitado, 6, editando_preco)){
        editando_preco = true; //p qnd clicar nele ne
    }
    //tava dando 50 de diferenca dentre um texto e outro no login, ai deixa so 10 pixels p mais nos textos p centralizar
    // c a caixinha la
    DrawText("Quantidade: ", 50, 160, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){200, 150, 400, 35}, quantidade_digitada, 4, editando_quantidade)){
        editando_quantidade = true; //esse vai p 150 no y, ta?? 
    }

    DrawText("Titulo:", 50, 210, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){200, 200, 400, 35}, titulo_digitado, 100, editando_titulo)){
        editando_titulo = true;
    }

    DrawText("Autor:", 50, 260, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){200, 250, 400, 35}, autor_digitado, 100, editando_autor)){
        editando_autor = true;
    }
    //TIRAR EXCECAO LA DO LIVRO Q C PRECO ZERO LANCA EXCECAO KKKKKKKK
    
    DrawText("Pais:", 50, 310, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){200, 300, 400, 35}, pais_digitado, 50, editando_pais)){
        editando_pais = true;
    }

    DrawText("Editora:", 50, 360, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){200, 350, 400, 35}, editora_digitada, 50, editando_editora)){
        editando_editora = true;
    }

    DrawText("CDD:", 50, 410, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){200, 400, 400, 35}, CDD_digitado, 15, editando_CDD)){
        editando_CDD = true;
    }

    DrawText("ISBN:", 50, 460, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){200, 450, 400, 35}, ISBN_digitado, 15, editando_ISBN)){
        editando_ISBN = true;
    }

    DrawText("Ano:", 50, 510, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){200, 500, 400, 35}, ano_digitado, 4, editando_ano)){
        editando_ano = true;
    }

    if(!Validador::is_inteiro(ano_digitado)){
        mensagem_erro = "Ano deve ser um numero inteiro";
    }
    else if(!Validador::is_inteiro(quantidade_digitada)){
        mensagem_erro = "A quantidade digitada deve ser um numero inteiro";
    }
    else if(!Validador::is_double(preco_digitado)){
        mensagem_erro = "O preco deve ser um numero real";
    }
    else{
        size_t parou1 = 0;
        preco = std::stod(preco_digitado, &parou1);

        size_t parou2 = 0;
        ano = std::stoi(ano_digitado, &parou2);

        size_t parou3 = 0;
        quantidade_pedida = std::stoi(quantidade_digitada, &parou3);
        

        if(!Validador::validar_dados(titulo_digitado, autor_digitado, pais_digitado, editora_digitada, ano, CDD_digitado
        , ISBN_digitado, 0)){
            return; //cancela a chamada da funcao
        }
        
        Livro livro_pedido(titulo_digitado, autor_digitado, pais_digitado, editora_digitada, ano, CDD_digitado, ISBN_digitado, 0);
        Acervo_Livro acervo;
        if(acervo.BuscarLivro(livro_pedido.get_ISBN()) != nullptr){ //ja tem desse livro no acervo
            int qtd_acervo = livro_pedido.get_quantidade_exemplares_total();
            mostrar_modal = true;
        }

        if(!Validador::validar_dados(livro_pedido, preco, quantidade_pedida)){
            return;
        }

        int id_pedido = funcionario_logado->solicitar_compra_de_livros(livro_pedido, preco, quantidade_pedida, *funcionario_logado);
        if(id_pedido == -1){
            mensagem_erro = "Nao foi possivel solicitar a compra";
        }

        mensagem_erro = "Pedido realizado com sucesso";

        if(mostrar_modal){ //mostrar uma mini janelinha ;)
            // DrawRectangle(0, 0, )

            //retangulo e o nome da tela
            GuiPanel((Rectangle){300, 300, 500, 250}, NULL);

        }
    }
    //chamar o validar inteiro la p 

}