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
#include "../include/Telas/TelaGerenciarBiblioteca.hpp"
#include "../include/Telas/TelaGerenciarPedidos.hpp"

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
    Conexao_bd::carregarUsuarios();
    Conexao_bd::carregarLivros();

    Conexao_bd::carregarPedidos();// Linha adicionada por Aline: Carrega os pedidos salvos do banco de dados na inicialização

    InitWindow(GetScreenWidth(), GetScreenHeight(), "NAHLA");
    SetTargetFPS(60);   

     // Telas telaAtual = TelaUsuario;
    Telas telaAtual = TelaLogin;
   std::shared_ptr<Usuario> usuarioTeste =
    std::make_shared<Usuario>(
        11,
        "2026000001",
        "senha",
        "Joao"
    );

// 2. Criar livro de teste
Livro livroTeste(
    "Codigo Limpo",
    "Robert C. Martin",
    "Estados Unidos",
    "Alta Books",
    2009,
    "005.1",
    "9788576082675",
    7
);

livroTeste.set_capa("design/imagens/codigo_limpo.png");

// 3. Inserir livro no acervo
acervoLivro.InserirLivroAcervo(livroTeste);

// 4. Registrar emprestimo
int id = Gerenciador_Emprestimo::pegar_livro_emprestado(
    usuarioTeste,
    livroTeste,
    acervoLivro
);

// 5. Solicitar devolucao
if (id > 0) {
    bool solicitado =
        Gerenciador_Emprestimo::solicitar_devolucao(id);
}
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

      if(TelaLogin::getUsuarioLogado() != nullptr && secaoAtual != SecaoTelaInicial::TeladeFora){
        if(TelaLogin::getUsuarioLogado()->get_id() == 10 || TelaLogin::getUsuarioLogado()->get_id() == 11 || TelaLogin::getUsuarioLogado()->get_id() == 14){
            desenharMenuUsuario(&telaAtual, acervoLivro);
        }else if(TelaLogin::getUsuarioLogado()->get_id() == 12){
            desenharMenuProfessor(&telaAtual, acervoLivro);
        }else if(TelaLogin::getUsuarioLogado()->get_id() == 13){
            desenharMenuBibliotecario(&telaAtual, acervoLivro);
          //  Bibliotecario* bibliotecario = dynamic_cast<Bibliotecario*>(TelaLogin::getUsuarioLogado().get());
           // TelaBibliotecario::desenharConteudoBibliotecario(&telaAtual, bibliotecario, acervoLivro, acervoPessoas);
           // desenharMenuBibliotecario();
        }
    }
     desenharHeader(&telaAtual);
  switch(telaAtual){
            case  TelaLogin:{
                 GuiUnlock();
                 DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), WHITE);
                TelaLogin::drawLogin(&telaAtual); 
                GuiLock();                                                           
                break;
            }
            case TelaUsuario: {//PRIORIDADE
                 GuiUnlock();
                TelaUsuario::drawTelaUsuario(&telaAtual, acervoLivro);
                break;
            }
            case TelaProfessor:{
                 GuiUnlock();
                TelaProfessor::drawTelaProfessor(&telaAtual, acervoLivro);
                break;
            }
            case TelaBibliotecario: {
                 GuiUnlock();
                Bibliotecario* bibliotecario_logado = dynamic_cast<Bibliotecario*>(TelaLogin::getUsuarioLogado().get());
                TelaBibliotecario::drawTelaBibliotecario(&telaAtual, bibliotecario_logado, acervoLivro, acervoPessoas); 
                break;
            }
            case TelaMeuPerfil:{ ///PRIORIDADE 2
                 GuiUnlock();
                TelaMeuPerfil::drawTelaMeuPerfil(&telaAtual, &(*(TelaLogin::getUsuarioLogado())));
                  ClearBackground(RAYWHITE);
                break;
            }
            case TelaMeusEmprestimos: {
                GuiUnlock();
                Usuario* usuario = TelaLogin::getUsuarioLogado().get();
                TelaMeusEmprestimos::drawTelaMeusEmprestimos(&telaAtual, usuario);
                 ClearBackground(RAYWHITE);
                break;
            }
            case TelaPedirLivro: {
                 GuiUnlock();
                Funcionario_Premium* funcionario = dynamic_cast<Funcionario_Premium*>(TelaLogin::getUsuarioLogado().get());
                TelaPedirLivro::drawTelaPedirLivro(&telaAtual, funcionario);
                ClearBackground(RAYWHITE);
                break;
            }
            case TelaMeusPedidos: {
                Usuario* usuario = TelaLogin::getUsuarioLogado().get(); //Aline adicionou essa linha
                TelaMeusPedidos::drawTelaMeusPedidos(&telaAtual,usuario); // adicionei usuario
                break;
            }
            case TelaGerenciarEmprestimos: {
                 GuiUnlock();
                Bibliotecario* bibliotecario = dynamic_cast<Bibliotecario*>(TelaLogin::getUsuarioLogado().get());
                TelaGerenciarEmprestimos::drawTelaGerenciarEmprestimos(&telaAtual, bibliotecario);
                break;
            }
            case TelaGerenciarBiblioteca: {
                GuiUnlock();
                Bibliotecario* bibliotecario = dynamic_cast<Bibliotecario*>(TelaLogin::getUsuarioLogado().get());
                TelaGerenciarBiblioteca::drawTelaGerenciarBiblioteca(&telaAtual, bibliotecario, acervoLivro, acervoPessoas);
                break;
            }
            case TelaGerenciarPedidos: {
                GuiUnlock();
                Bibliotecario* bibliotecario = dynamic_cast<Bibliotecario*>(TelaLogin::getUsuarioLogado().get());
                TelaGerenciarPedidos::drawTelaGerenciarPedidos(&telaAtual, bibliotecario, acervoLivro, acervoPessoas);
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