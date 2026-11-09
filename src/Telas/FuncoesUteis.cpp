#include "FuncoesUteis.hpp"
#include "Usuario.hpp"
int opcaodropdown = 0;
bool editandodropdown = false;
bool dropdownaberto = false;
bool exibirconfirmacao = false;
int opcaoMenu = 0;
SecaoTelaInicial secaoAtual = SecaoTelaInicial::Inicio;
float ajustarx(int x){
     return (GetScreenWidth() - x)/2;
}

float ajustary(int y){
     return (GetScreenHeight() - y)/2;
}

int ajustarConteudoX(int larguraElemento) {
    int larguraDisponivel = GetScreenWidth() - 280;

    return 280 + (larguraDisponivel - larguraElemento) / 2;
}

float ajustarxModal(int posxModal, int largura_modal, int largura_elemento){ //se for texto, aq p chamar usa measure text
    return posxModal + (largura_modal - largura_elemento) / 2;
}

void desenharHeader(Telas* telaAtual){

    const int alturaHeader = 70;
    const int margem = 25;
     DrawRectangle(
        0, 0,
        GetScreenWidth(),
        alturaHeader,
        (Color){151, 232, 255, 255}
    );

    DrawLine(
        0, alturaHeader,
        GetScreenWidth(), alturaHeader,
        (Color){110, 200, 230, 255}
    );
     DrawText("NAHLA - Biblioteca",20,22,25,WHITE);

    if(GuiDropdownBox(
    (Rectangle){GetScreenWidth() - 160 - 20, 15, 160, 40},
       GuiIconText(ICON_PLAYER, "Minha conta;Meu Perfil;Sair"),
    &opcaodropdown,
    dropdownaberto)){
        if(dropdownaberto){
            if(opcaodropdown == 1)
                *telaAtual = TelaMeuPerfil;
            else if(opcaodropdown == 2 ) {
                exibirconfirmacao = true;
            }
        }

        dropdownaberto = !dropdownaberto;
    }
    if(exibirconfirmacao){
         int botaoSelecionado = -1;
        GuiMessageBox({250, 180, 300, 160},"Confirmar saida","Deseja realmente sair?","Sim;Nao",&botaoSelecionado);
        
    if (botaoSelecionado == 1) {
        opcaodropdown = 0;
        *telaAtual = TelaLogin;
        exibirconfirmacao = false;
    }
    else if (botaoSelecionado == 0 || botaoSelecionado == 2) {
        opcaodropdown = 0;
        exibirconfirmacao = false;

    }
    }
}

void desenharMenuUsuario(){
      // Fundo do menu
    DrawRectangle(0, 70, 280, GetScreenHeight() - 70, WHITE);

    // Linha que separa o menu do resto da tela
    DrawLine(280, 70, 280, GetScreenHeight(), LIGHTGRAY);

    // Título
    DrawText("NAVEGACAO", 20, 95, 15, GRAY);

     GuiToggleGroup(
    {20, 130, 240, 55},
    "Inicio\nAcervo\nMeus emprestimos",
    &opcaoMenu
);

     switch (opcaoMenu)
     {
     case 0:
          secaoAtual = SecaoTelaInicial::Inicio;
          break;
     case 1: 
          secaoAtual = SecaoTelaInicial::Acervo;
          break;  
     case 2: 
          secaoAtual = SecaoTelaInicial::MeusEmprestimos;
     default:
          break;
     }     

}

void desenharMenuProfessor(){
   
    // Fundo do menu
    DrawRectangle(0, 70, 280, GetScreenHeight() - 70, WHITE);

    // Linha que separa o menu do resto da tela
    DrawLine(280, 70, 280, GetScreenHeight(), LIGHTGRAY);

    // Título
    DrawText("NAVEGACAO", 20, 95, 15, GRAY);

     GuiToggleGroup(
    {20, 130, 240, 55},
    "Inicio\nAcervo\nMeus emprestimos\nMeus Pedidos\nPedir Livro",
    &opcaoMenu
);

     switch (opcaoMenu)
     {
     case 0:
          secaoAtual = SecaoTelaInicial::Inicio;
          break;
     case 1: 
          secaoAtual = SecaoTelaInicial::Acervo;  
          break;
     case 2:
          secaoAtual = SecaoTelaInicial::MeusEmprestimos;
          break;
     case 3: 
          secaoAtual = SecaoTelaInicial::MeusPedidos;
          break;
     case 4: 
          secaoAtual = SecaoTelaInicial::PedirLivro;
          break;
     default:
          break;
     }     

}

void desenharMenuBibliotecario(){
   // Fundo do menu
    DrawRectangle(0, 70, 280, GetScreenHeight() - 70, WHITE);

    // Linha que separa o menu do resto da tela
    DrawLine(280, 70, 280, GetScreenHeight(), LIGHTGRAY);

    // Título
    DrawText("NAVEGACAO", 20, 95, 15, GRAY);

     GuiToggleGroup(
    {20, 130, 240, 55},
    "Inicio\nAcervo\nMeus emprestimos\nMeus Pedidos\nPedir Livro\nGerenciar Emprestimos\nGerenciar Biblioteca",
    &opcaoMenu
);

     switch (opcaoMenu)
     {
     case 0:
          secaoAtual = SecaoTelaInicial::Inicio;
          break;
     case 1: 
          secaoAtual = SecaoTelaInicial::Acervo;  
          break;
     case 2:
          secaoAtual = SecaoTelaInicial::MeusEmprestimos;
          break;
     case 3: 
          secaoAtual = SecaoTelaInicial::MeusPedidos;
          break;
     case 4: 
          secaoAtual = SecaoTelaInicial::PedirLivro;
          break;
     case 5: 
          secaoAtual = SecaoTelaInicial::GerenciarEmprestimos;
          break;
     case 6:
          secaoAtual = SecaoTelaInicial::GerenciarBiblioteca;
          break;
     default:
          break;
     }     

}