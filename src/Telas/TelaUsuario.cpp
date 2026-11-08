#include "../../include/Telas/TelaUsuario.hpp"
#include "raygui.h"
#include "raylib.h"
#include "TelaLogin.hpp"
#include "FuncoesUteis.hpp"
#include "Acervo_Livro.hpp"
#include "Livro.hpp"
#include "TelaPedirLivro.hpp"
#include "TelaMeusPedidos.hpp"
#include "TelaGerenciarEmprestimos.hpp"
bool TelaUsuario::exibir = true;
char TelaUsuario::textoBusca[128] = "";
bool TelaUsuario::editandoBusca = false;

void TelaUsuario::desenharInicio(Telas* telaAtual){
    DrawText(
        "Bem-vindo a NAHLA!",
        ajustarConteudoX(230), 110,
        28,
        DARKBLUE
    );

     DrawText(
        "Seu espaço para explorar a biblioteca.",
        ajustarConteudoX(230) + 25, 140,
        10,
        DARKGRAY
    );

     DrawText("Acesso rapido", ajustarConteudoX(230), 180, 22, BLACK);
      if (GuiButton({ajustarConteudoX(230), 230, 250, 50}, "Buscar livros")) {
        secaoAtual = SecaoTelaInicial::Acervo;
        opcaoMenu = 1;
    }
    
    if (GuiButton({ajustarConteudoX(230), 290, 250, 50}, "Meus emprestimos")) {
        *telaAtual = TelaMeusEmprestimos;
        desenharHeader(telaAtual);
        desenharMenuUsuario();
    }
}

void TelaUsuario::desenharAcervo(Telas* telaAtual,Acervo_Livro& acervoLivro ){
     DrawText(
        "Acervo de livros",
        ajustarConteudoX(230), 110,
        28,
        DARKBLUE
    );

     DrawText(
        "Encontre o livro que voce procura.",
        ajustarConteudoX(230), 150,
        18,
        DARKGRAY
    );

    if (GuiTextBox(
        {ajustarConteudoX(230), 200, 350, 40},
        textoBusca,
        sizeof(textoBusca),
        editandoBusca
    )) {
        editandoBusca = !editandoBusca;
    }

    int y = 250;

    for (const auto& it : acervoLivro.getListaAcervoLivro()) {
       const Livro &livro = it.second;


    DrawText(
        livro.get_titulo().c_str(),
        ajustarConteudoX(330), y,
        20,
        BLACK
    );

    y += 130;
    }
}

void TelaUsuario::desenharConteudoUsuario(Telas* telaAtual, Acervo_Livro acervoLivro){
    desenharHeader(telaAtual);
    switch (secaoAtual)
    {
    case SecaoTelaInicial::Inicio:
        desenharInicio(telaAtual);
        break;
    
    case SecaoTelaInicial::Acervo:
        desenharAcervo(telaAtual, acervoLivro);
        break;
    // case SecaoTelaInicial::PedirLivro:
    //     TelaPedirLivro::drawTelaPedirLivro(telaAtual,);
    case SecaoTelaInicial::MeusEmprestimos:
        *telaAtual = TelaMeusEmprestimos;
    // case SecaoTelaInicial::GerenciarEmprestimos:
    //     TelaGerenciarEmprestimos::drawTelaGerenciarEmprestimos()
    
    default:
        break;
    }


    if(exibir){
    acervoLivro.ExibirListaAcervo();
    exibir = false;
    }
}
void TelaUsuario::drawTelaUsuario(Telas* telaAtual, Acervo_Livro& acervoLivro){
    //////////////////////////////////////////////////////////////////////////////////  HEADER
   
    desenharConteudoUsuario(telaAtual, acervoLivro);
    desenharMenuUsuario();
    //desenharMenuBibliotecario();
}



