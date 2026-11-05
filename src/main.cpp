///////////////////////////////////////// MAIN Q TAVA, MOVER ISSO P OUTRO LUGAR, N SEI ONDE ENT DEIXEI AQ

#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#undef RAYGUI_IMPLEMENTATION
#include "Conexao_bd.hpp"
#include "../include/Telas/FuncoesUteis.hpp"
#include "../include/Telas/TelaBibliotecario.hpp"
#include "../include/Telas/TelaGerenciarEmprestimos.hpp"
#include "../include/Telas/TelaLivroEspecifico.hpp"
#include "../include/Telas/TelaLogin.hpp"
#include "../include/Telas/TelaMeuPerfil.hpp"
#include "../include/Telas/TelaMeusEmprestimos.hpp"
#include "../include/Telas/TelaMeusPedidos.hpp"
#include "../include/Telas/TelaProfessor.hpp"
#include "../include/Telas/TelaUsuario.hpp"
#include "../include/Telas/TelaPedirLivro.hpp"

void DrawGrid2D(int espacamento)
{
    int largura = GetScreenWidth();
    int altura = GetScreenHeight();

    Color corGrade = {220, 220, 220, 255};
    Color corTexto = {120, 120, 120, 255};

    // Eixo X
    for (int x = 0; x <= largura; x += espacamento)
    {
        DrawLine(x, 0, x, altura, corGrade);

        DrawText(TextFormat("%d", x),
                 x + 3, 5, 10, corTexto);
    }

    // Eixo Y
    for (int y = 0; y <= altura; y += espacamento)
    {
        DrawLine(0, y, largura, y, corGrade);

        DrawText(TextFormat("%d", y),
                 5, y + 3, 10, corTexto);
    }
}
int main()
{   
    //Acervos
    Acervo_Livro acervoLivro;
    Acervo_Pessoas acervoPessoas;

    Conexao_bd::inicializarBanco();
    Conexao_bd::carregarUsuarios(acervoPessoas);
    Conexao_bd::carregarLivros();
    InitWindow(800, 600, "NAHLA - Login");
    SetTargetFPS(60);

    Telas telaAtual = TelaLogin;
   

    char matricula[30] = "";
    char senha[30] = "";

    bool editandoMatricula = false;
    bool editandoSenha = false;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawGrid2D(50); 

    //     TelaProfessor, //tela 2
    // TelaBibliotecario, //tela 3
    // TelaMeuPerfil, //tela 4
    // TelaMeusEmprestimos, //tela 5
    // TelaLivroEspecifico, //tela 6
    // TelaPedirLivro, //tela 7 ; tela p pedir livro qnd ele ainda n existe(so disponivel p func premium)
    // TelaMeusPedidos, //tela 8
    // TelaGerenciarEmprestimos
        switch(telaAtual){
            case  TelaLogin:
                TelaLogin::drawLogin(&telaAtual);                                                            
                // desenharTelaLogin(&telaAtual); //OBS: tem q ter isso no hpp da tela, ta? 
                break;
            case TelaUsuario: //PRIORIDADE
                TelaUsuario::drawTelaUsuario(&telaAtual, acervoLivro, acervoPessoas);
                break;
            case TelaProfessor:
                TelaProfessor::drawTelaProfessor(&telaAtual);
                break;
            case TelaBibliotecario:
                TelaBibliotecario::drawTelaBibliotecario(&telaAtual); //tipo isso, vai passar como ponteiro p la
                break;
            case TelaMeuPerfil: ///PRIORIDADE 2
                TelaMeuPerfil::drawTelaMeuPerfil(&telaAtual);
                break;
            case TelaMeusEmprestimos:
                TelaMeusEmprestimos::drawTelaMeusEmprestimos(&telaAtual);
                break;
            case TelaLivroEspecifico:
                TelaLivroEspecifico::drawTelaLivroEspecifico(&telaAtual);
                break;
            case TelaPedirLivro:
                TelaPedirLivro::drawTelaPedirLivro(&telaAtual);
                break;
            case TelaMeusPedidos:
                TelaMeusPedidos::drawTelaMeusPedidos(&telaAtual);
                break;
            case TelaGerenciarEmprestimos:
                TelaGerenciarEmprestimos::drawTelaGerenciarEmprestimos(&telaAtual);
                break;
            default:
                break;
        }
       
        EndDrawing();
    }

    CloseWindow();
    return 0;
}



// #include "raylib.h"
// #define RAYGUI_IMPLEMENTATION
// #include "raygui.h"
// #include "Funcoes_Uteis.hpp"
// #include "Tela_Usuario.hpp"
// #include "Tela_Bibliotecario.hpp"
// //incluir os headers das telas aq!!

// int main(){
//     InitWindow(800, 600, "NAHLA"); //esse e o nome da janela e suas medidas, se quiserem mudar o nome, so lembra q vai 
//     //ser o msm p tds telas
//     SetTargetFPS(60);

//     //ta assim aq, mas qnd quiser testar uma tela em especifico, troca esse tela login pela tela q vai testar p ja ir direto p ela
//     Telas telaAtual = Tela_Login;

//     while(!WindowShouldClose()){
//         BeginDrawing();
//         ClearBackground(RAYWHITE);
//         DrawGrid(10, 50); //isso aq gera uma malha quadriculada p ficar mais facil de posicionar os botoes, cada quadradinho 
//         //vai ter 10 quadrados p cada lado a partir do meio da tela, cada um c 50 pixels de tamanho, da p mudar, se quiserem
//         switch(telaAtual){
//             case  Tela_Login:
//                 // desenharTelaLogin(&telaAtual); //OBS: tem q ter isso no hpp da tela, ta? 
//                 break;
//             case Tela_Usuario: //PRIORIDADE
//                 desenharTelaUsuario(&telaAtual);
//                 break;
//             case Tela_Professor:
//                 //desenharTelaProfessor(&telaAtual)
//                 break;
//             case Tela_Bibliotecario:
//                 desenharTelaBibliotecario(&telaAtual); //tipo isso, vai passar como ponteiro p la
//                 break;
//             case Tela_Meu_Perfil: ///PRIORIDADE 2
//                 //desenharTelaMeuPerfil(&telaAtual);
//                 break;
//             case Tela_Meus_Emprestimos:
//                 //desenharTelaMeusEmprestimos(&telaAtual);
//                 break;
//             case Tela_Livro_Especifico:
//                 //n sei como ficaria o nome p essa, se achar melhor mudar trocar nome em funcoes uteis tbm pq e o nome  q ta la
//                 //desenharTelaLivroEspecifico(&telaAtual);
//                 break;
//             case Tela_Meus_Pedidos:
//                 //desenharTelaMeusPedidos(&telaAtual);
//                 break;
//             default:
//                 break;
//         }
//         EndDrawing();
//     }

//     CloseWindow();
//     return 0;
// }