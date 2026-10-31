///////////////////////////////////////// MAIN Q TAVA, MOVER ISSO P OUTRO LUGAR, N SEI ONDE ENT DEIXEI AQ

#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

int main()
{
    InitWindow(800, 600, "NAHLA - Login");
    SetTargetFPS(60);

    char matricula[30] = "";
    char senha[30] = "";

    bool editandoMatricula = false;
    bool editandoSenha = false;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("NAHLA - LOGIN", 300, 100, 30, DARKBLUE);

        DrawText("Matricula:", 250, 200, 20, BLACK);

        if (GuiTextBox(
                (Rectangle){250, 230, 300, 35},
                matricula, 30, editandoMatricula))
        {
            editandoMatricula = !editandoMatricula;
            editandoSenha = false;
        }

       

        if (GuiTextBox(
                (Rectangle){250, 320, 300, 35},
                senha, 30, editandoSenha))
        {
            editandoSenha = !editandoSenha;
            editandoMatricula = false;
        }

        if (GuiButton(
                (Rectangle){300, 400, 200, 40},
                "Entrar"))
        {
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