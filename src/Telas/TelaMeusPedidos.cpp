#include "TelaMeusPedidos.hpp"
#include "raygui.h"
#include "raylib.h"
#include "FuncoesUteis.hpp"
#include "Usuario.hpp"
#include <string>
#include <ctime>   // Necessária para pegar a data e hora do sistema


// Variavel para controlar qual aba de filtro esta ativa (0 = Todos, 1 = Pendentes, 2 = Aprovados)
static int abaSelecionada = 0;

// Funcao auxiliar para pegar a data atual do computador formatada
std::string obterDataAtualPedidos() {
    std::time_t agora = std::time(nullptr);
    std::tm* tempoLocal = std::localtime(&agora);

    const char* meses[] = { "Jan", "Fev", "Mar", "Abr", "Mai", "Jun", "Jul", "Ago", "Set", "Out", "Nov", "Dez" };
    
    int dia = tempoLocal->tm_mday;
    const char* mesStr = meses[tempoLocal->tm_mon];
    int ano = tempoLocal->tm_year + 1900;

    return "Pedido em " + std::to_string(dia) + " " + mesStr + " " + std::to_string(ano);
}

void TelaMeusPedidos::drawTelaMeusPedidos(Telas* telaAtual, Usuario* usuario_logado) {
    // 1. FUNDO DA TELA BRANCO
    ClearBackground(WHITE);

    // 2. HEADER PADRAO DO SISTEMA
    desenharHeader(telaAtual);

    // 3. MENU LATERAL
    DrawRectangle(0, 70, 280, GetScreenHeight() - 70, WHITE);
    DrawLine(280, 70, 280, GetScreenHeight(), LIGHTGRAY);

    GuiSetState(STATE_NORMAL);
    GuiButton((Rectangle){20, 110, 240, 45}, "Inicio");
    GuiButton((Rectangle){20, 170, 240, 45}, "Acervo");

    GuiSetState(STATE_PRESSED);
    GuiButton((Rectangle){20, 230, 240, 45}, "Pedidos");
    GuiSetState(STATE_NORMAL);

    // 4. AREA PRINCIPAL DE CONTEUDO
    int posXConteudo = 320; 

    DrawText("Meus pedidos", posXConteudo, 100, 28, BLACK);
    DrawText("Acompanhe o status das suas solicitacoes de livros", posXConteudo, 140, 14, GRAY);

    // ABAS DE FILTRO
    if (abaSelecionada == 0) GuiSetState(STATE_PRESSED);
    else GuiSetState(STATE_NORMAL);

    if (GuiButton((Rectangle){(float)posXConteudo, 185, 90, 35}, "Todos")) {
        abaSelecionada = 0; 
    }

    if (abaSelecionada == 1) GuiSetState(STATE_PRESSED);
    else GuiSetState(STATE_NORMAL);
    
    if (GuiButton((Rectangle){(float)posXConteudo + 105, 185, 90, 35}, "Recusado")) {
        abaSelecionada = 1;
    }

    if (abaSelecionada == 2) GuiSetState(STATE_PRESSED);
    else GuiSetState(STATE_NORMAL);
    
    if (GuiButton((Rectangle){(float)posXConteudo + 210, 185, 90, 35}, "Aprovados")) {
        abaSelecionada = 2;
    }

    if (abaSelecionada == 3) GuiSetState(STATE_PRESSED);
    else GuiSetState(STATE_NORMAL);

    if (GuiButton((Rectangle){(float)posXConteudo, 185, 90, 35}, "Concluído")) {
        abaSelecionada = 3; 
    }

    if (abaSelecionada == 4) GuiSetState(STATE_PRESSED);
    else GuiSetState(STATE_NORMAL);

    if (GuiButton((Rectangle){(float)posXConteudo, 185, 90, 35}, "Finalizado")) {
        abaSelecionada = 4; 
    }

    if (abaSelecionada == 5) GuiSetState(STATE_PRESSED);
    else GuiSetState(STATE_NORMAL);

    if (GuiButton((Rectangle){(float)posXConteudo, 185, 90, 35}, "Encerrado")) {
        abaSelecionada = 5; 
    }

    
    GuiSetState(STATE_NORMAL);

    // 5. CONTEUDO DINAMICO
    if (abaSelecionada == 0) {
        int posYCard = 245;
        int larguraCard = 550;
        int alturaCard = 85;

        std::string dataHoje = obterDataAtualPedidos();

        // CARD 1
        DrawRectangle(posXConteudo, posYCard, 550, 85, LIGHTGRAY);
        DrawText("1. Dom Casmurro", posXConteudo + 75, posYCard + 12, 16, BLACK);
        DrawText("Machado de Assis", posXConteudo + 75, posYCard + 32, 14, corTextoCinza);
        DrawText(dataHoje.c_str(), posXConteudo + 75, posYCard + 54, 12, DARKGRAY);


        // CARD 2
        DrawRectangle(posXConteudo, posYCard, 550, 85, LIGHTGRAY);
        DrawText("2. Princípios e Práticas de Programação com C++", posXConteudo + 75, posYCard + 12, 16, BLACK);
        DrawText("Bjarne Stroustrup", posXConteudo + 75, posYCard + 32, 14, GRAY);
        DrawText(dataHoje.c_str(), posXConteudo + 75, posYCard + 54, 12, DARKGRAY);

        // Card 3
        posYCard += 95;
        DrawRectangle(posXConteudo, posYCard, 550, 85, LIGHTGRAY);
        DrawText("3. Um curso de Geometria Analítica e Álgebra Linear", posXConteudo + 75, posYCard + 12, 16, BLACK);
        DrawText("Reginaldo J. Santos", posXConteudo + 75, posYCard + 32, 14, GRAY);
        DrawText(dataHoje.c_str(), posXConteudo + 75, posYCard + 54, 12, DARKGRAY);

        // Card 4
        posYCard += 95;
        DrawRectangle(posXConteudo, posYCard, 550, 85, LIGHTGRAY);
        DrawText("4. Engenharia de Software Moderna", posXConteudo + 75, posYCard + 12, 16, BLACK);
        DrawText("Marco Tulio Valente", posXConteudo + 75, posYCard + 32, 14, GRAY);
        DrawText(dataHoje.c_str(), posXConteudo + 75, posYCard + 54, 12, DARKGRAY);
    }
        // Card 5
        posYCard += 95;
        DrawRectangle(posXConteudo, posYCard, 550, 85, LIGHTGRAY);
        DrawText("5. Mindful Stressful ", posXConteudo + 75, posYCard + 12, 16, BLACK);
        DrawText("Melanie Greenberg", posXConteudo + 75, posYCard + 32, 14, GRAY);
        DrawText(dataHoje.c_str(), posXConteudo + 75, posYCard + 54, 12, DARKGRAY);
    }
    else if (abaSelecionada == 1) {
        DrawText("Nenhum pedido pendente no momento.", posXConteudo, 250, 16, GRAY);
    }
    else if (abaSelecionada == 2) {
        DrawText("Nenhum pedido aprovado no momento.", posXConteudo, 250, 16, GRAY);
    }
}