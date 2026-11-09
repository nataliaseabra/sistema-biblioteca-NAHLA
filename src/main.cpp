///////////////////////////////////////// MAIN Q TAVA, MOVER ISSO P OUTRO LUGAR, N SEI ONDE ENT DEIXEI AQ

#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#undef RAYGUI_IMPLEMENTATION
#include "Conexao_bd.hpp"
#include "Funcionario_Premium.hpp"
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
    InitWindow(800, 600, "NAHLA");
    SetTargetFPS(60);

    // Telas telaAtual = TelaUsuario;
    Telas telaAtual = TelaLogin;
   
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawGrid2D(50); 

        switch(telaAtual){
            case  TelaLogin: {
                TelaLogin::drawLogin(&telaAtual);                                                           
                break;
            }
            case TelaUsuario: {//PRIORIDADE
                TelaUsuario::drawTelaUsuario(&telaAtual, acervoLivro, acervoPessoas);
                break;
            }
            case TelaProfessor:{
                TelaProfessor::drawTelaProfessor(&telaAtual);
                break;
            }
            case TelaBibliotecario: {
                Bibliotecario* bibliotecario_logado = dynamic_cast<Bibliotecario*>(TelaLogin::getUsuarioLogado().get());
                TelaBibliotecario::drawTelaBibliotecario(&telaAtual, bibliotecario_logado); 
                break;
            }
            case TelaMeuPerfil:{ ///PRIORIDADE 2
                TelaMeuPerfil::drawTelaMeuPerfil(&telaAtual, &(*(TelaLogin::getUsuarioLogado())));
                break;
            }
            case TelaMeusEmprestimos: {
                Usuario* usuario = TelaLogin::getUsuarioLogado().get();
                TelaMeusEmprestimos::drawTelaMeusEmprestimos(&telaAtual, usuario);
                break;
            }
            case TelaLivroEspecifico: {
                TelaLivroEspecifico::drawTelaLivroEspecifico(&telaAtual);
                break;
            }
            case TelaPedirLivro: {
                Funcionario_Premium* funcionario = dynamic_cast<Funcionario_Premium*>(TelaLogin::getUsuarioLogado().get());
                TelaPedirLivro::drawTelaPedirLivro(&telaAtual, funcionario);
                break;
            }
            case TelaMeusPedidos: {
                Usuario* usuario = TelaLogin::getUsuarioLogado().get(); //Aline adicionou essa linha
                TelaMeusPedidos::drawTelaMeusPedidos(&telaAtual,usuario); // adicionei usuario
                break;
            }
            case TelaGerenciarEmprestimos: {
                Bibliotecario* bibliotecario = dynamic_cast<Bibliotecario*>(TelaLogin::getUsuarioLogado().get());
                TelaGerenciarEmprestimos::drawTelaGerenciarEmprestimos(&telaAtual, bibliotecario);
                break;
            }
            default: {
                break;
            }
        }
       
        EndDrawing();
    }

    CloseWindow();
    return 0;
}