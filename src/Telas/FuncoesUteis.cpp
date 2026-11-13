#include "FuncoesUteis.hpp"
#include "Usuario.hpp"
#include "TelaUsuario.hpp"
int opcaodropdown = 0;
bool editandodropdown = false;
bool dropdownaberto = false;
bool exibirconfirmacao = false;
int opcaoMenu = 0;
bool abriroutratela = false;
SecaoTelaInicial secaoAtual = SecaoTelaInicial::Inicio;
float ajustarx(int x){
     return (GetScreenWidth() - x)/2;
}

float ajustary(int y){
     return (GetScreenHeight() - y)/2;
}

float ajustarConteudoX(int larguraElemento) {
    int larguraDisponivel = GetScreenWidth() - 280;

    return 280 + (larguraDisponivel - larguraElemento) / 2;
}

float ajustarxModal(int posxModal, int largura_modal, int largura_elemento){ //se for texto, aq p chamar usa measure text
    return posxModal + (largura_modal - largura_elemento) / 2;
}

void desenharHeader(Telas* telaAtual){
      if(TelaUsuario::getabrirOutraTela() || exibirconfirmacao){
          GuiDisable();
     }else{
          GuiEnable();
     }
    const int alturaHeader = 70;
//     const int margem = 25;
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
            if(opcaodropdown == 1){
                opcaoMenu = -1;
                *telaAtual = TelaMeuPerfil;
            }
            else if(opcaodropdown == 2 ) {
                exibirconfirmacao = true;
                    opcaoMenu = 0;
               }
        }

        dropdownaberto = !dropdownaberto;
    }
    if(exibirconfirmacao){
     GuiEnable();
           opcaodropdown = 0;
         int botaoSelecionado = -1;
        GuiMessageBox({800, 400, 300, 160},"Confirmar saida","Deseja realmente sair?","Sim;Nao",&botaoSelecionado);
    if (botaoSelecionado == 1) {
        opcaodropdown = 0;
        secaoAtual = TeladeFora;
        *telaAtual = TelaLogin;
        exibirconfirmacao = false;
    }
    else if (botaoSelecionado == 0 || botaoSelecionado == 2) {
        exibirconfirmacao = false;

    }
    }
}


void desenharMenuUsuario(Telas* telaAtual, Acervo_Livro acervoLivro){
     if(TelaUsuario::getabrirOutraTela() || exibirconfirmacao){
          GuiDisable();
     }else{
          GuiEnable();
     }
     // Fundo do menu
    DrawRectangle(0, 70, 280, GetScreenHeight() - 70, WHITE);

    // Linha que separa o menu do resto da tela
    DrawLine(280, 70, 280, GetScreenHeight(), LIGHTGRAY);

    // Título
    DrawText("Menu Principal", 20, 95, 15, GRAY);

     GuiToggleGroup(
    {20, 130, 240, 55},
    "Inicio\nAcervo\nMeus emprestimos",
    &opcaoMenu
);

     switch (opcaoMenu)
     {
     case 0:
          secaoAtual = SecaoTelaInicial::Inicio;
          TelaUsuario::desenharInicio(telaAtual); //testar se da para fazer um if do secaoAtual no usuario 
          *telaAtual = TelaUsuario;
          ClearBackground(RAYWHITE);
          break;
     case 1: 
          secaoAtual = SecaoTelaInicial::Acervo;
          TelaUsuario::desenharAcervo(telaAtual, acervoLivro );
          *telaAtual = TelaUsuario;
          ClearBackground(RAYWHITE);
          break;  
     case 2: 
          secaoAtual = SecaoTelaInicial::MeusEmprestimos;
          *telaAtual = TelaMeusEmprestimos;
          ClearBackground(RAYWHITE);
     default:
          break;
     }     

}

void desenharMenuProfessor(Telas* telaAtual, Acervo_Livro acervoLivro){
    if(TelaUsuario::getabrirOutraTela() || exibirconfirmacao){
          GuiDisable();
     }else{
          GuiEnable();
     }
    // Fundo do menu
    DrawRectangle(0, 70, 280, GetScreenHeight() - 70, WHITE);

    // Linha que separa o menu do resto da tela
    DrawLine(280, 70, 280, GetScreenHeight(), LIGHTGRAY);

    // Título
    DrawText("Menu Principal", 20, 95, 15, GRAY);

     GuiToggleGroup(
    {20, 130, 240, 55},
    "Inicio\nAcervo\nMeus emprestimos\nMeus Pedidos\nPedir Livro",
    &opcaoMenu
);
    switch (opcaoMenu)
     {
     case 0:
          secaoAtual = SecaoTelaInicial::Inicio;
          TelaUsuario::desenharInicio(telaAtual);
          *telaAtual = TelaUsuario;
          ClearBackground(RAYWHITE);
          break;
     case 1: 
          secaoAtual = SecaoTelaInicial::Acervo;
          TelaUsuario::desenharAcervo(telaAtual, acervoLivro );
          *telaAtual = TelaUsuario;
          ClearBackground(RAYWHITE);
          break;  
     case 2: 
          secaoAtual = SecaoTelaInicial::MeusEmprestimos;
          *telaAtual = TelaMeusEmprestimos;
          ClearBackground(RAYWHITE);
          break;
     case 3: 
          secaoAtual = SecaoTelaInicial::MeusPedidos;
           *telaAtual = TelaMeusPedidos;
          ClearBackground(RAYWHITE);
          break;
     case 4: 
          secaoAtual = SecaoTelaInicial::PedirLivro;
          *telaAtual = TelaPedirLivro;
          ClearBackground(RAYWHITE);
          break;
     default:
          break;
     }     

}

void desenharMenuBibliotecario(Telas* telaAtual, Acervo_Livro acervoLivro){
      if(TelaUsuario::getabrirOutraTela() || exibirconfirmacao){
          GuiDisable();
     }else{
          GuiEnable();
     }
   // Fundo do menu
    DrawRectangle(0, 70, 280, GetScreenHeight() - 70, WHITE);

    // Linha que separa o menu do resto da tela
    DrawLine(280, 70, 280, GetScreenHeight(), LIGHTGRAY);

    // Título
    DrawText("Menu Principal", 20, 95, 15, GRAY);

     GuiToggleGroup({20, 130, 240, 55},

    "Inicio\nAcervo\nMeus emprestimos\nMeus Pedidos\nPedir Livro\nGerenciar Emprestimos\nGerenciar Biblioteca\nGerenciar Pedidos",

    &opcaoMenu
);

     switch (opcaoMenu)
     {
       case 0:
          secaoAtual = SecaoTelaInicial::Inicio;
          TelaUsuario::desenharInicio(telaAtual);
          *telaAtual = TelaUsuario;
          ClearBackground(RAYWHITE);
          break;
     case 1: 
          secaoAtual = SecaoTelaInicial::Acervo;
          TelaUsuario::desenharAcervo(telaAtual, acervoLivro );
          *telaAtual = TelaUsuario;
          ClearBackground(RAYWHITE);
          break;  
     case 2: 
          secaoAtual = SecaoTelaInicial::MeusEmprestimos;
          *telaAtual = TelaMeusEmprestimos;
          ClearBackground(RAYWHITE);
          break;
     case 3: 
          secaoAtual = SecaoTelaInicial::MeusPedidos;
           *telaAtual = TelaMeusPedidos;
          ClearBackground(RAYWHITE);
          break;
     case 4: 
          secaoAtual = SecaoTelaInicial::PedirLivro;
          *telaAtual = TelaPedirLivro;
          ClearBackground(RAYWHITE);
          break;
     case 5: 
          secaoAtual = SecaoTelaInicial::GerenciarEmprestimos;
          *telaAtual = TelaGerenciarEmprestimos;
          ClearBackground(RAYWHITE);
          break;
     case 6:
          secaoAtual = SecaoTelaInicial::GerenciarBiblioteca;
          *telaAtual = TelaGerenciarBiblioteca;
          ClearBackground(RAYWHITE);
          break;
     case 7:
          secaoAtual = SecaoTelaInicial::GerenciarPedidos;
          *telaAtual = TelaGerenciarPedidos;
          ClearBackground(RAYWHITE);
          break;
     default:
          break;
     }     

}