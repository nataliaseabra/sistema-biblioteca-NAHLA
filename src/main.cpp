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
    InitWindow(GetScreenWidth(), GetScreenHeight(), "NAHLA");
    SetTargetFPS(60);   

     // Telas telaAtual = TelaUsuario;
    Telas telaAtual = TelaUsuario;
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        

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
                TelaLogin::drawLogin(&telaAtual); {                                                          
                break;
            }
            case TelaUsuario: {//PRIORIDADE
                TelaUsuario::drawTelaUsuario(&telaAtual, acervoLivro);
                break;
            }
            case TelaProfessor:{
                TelaProfessor::drawTelaProfessor(&telaAtual, acervoLivro);
                break;
            }
            case TelaBibliotecario: {
                Bibliotecario* bibliotecario_logado = dynamic_cast<Bibliotecario*>(TelaLogin::getUsuarioLogado().get());
                TelaBibliotecario::drawTelaBibliotecario(&telaAtual, bibliotecario_logado, acervoLivro, acervoPessoas); 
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
                TelaMeusPedidos::drawTelaMeusPedidos(&telaAtual);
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
        DrawGrid2D(50); 
        EndDrawing();
    }

    CloseWindow();
    return 0;
}