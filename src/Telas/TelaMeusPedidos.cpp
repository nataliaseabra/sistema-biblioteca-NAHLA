#include "TelaMeusPedidos.hpp"
#include "raygui.h"
#include "raylib.h"
#include "FuncoesUteis.hpp"
#include <string>
#include <ctime>   // Necessária para pegar a data e hora do sistema

// Variável para controlar qual aba está ativa (0 = Todos, 1 = Pendentes, 2 = Aprovados)
static int abaSelecionada = 0;

// Função auxiliar para pegar a data atual do computador formatada
std::string obterDataAtualPedidos() {
    std::time_t agora = std::time(nullptr);
    std::tm* tempoLocal = std::localtime(&agora);

    const char* meses[] = { "Jan", "Fev", "Mar", "Abr", "Mai", "Jun", "Jul", "Ago", "Set", "Out", "Nov", "Dez" };
    
    int dia = tempoLocal->tm_mday;
    const char* mesStr = meses[tempoLocal->tm_mon];
    int ano = tempoLocal->tm_year + 1900;

    return "Pedido em " + std::to_string(dia) + " " + mesStr + " " + std::to_string(ano);
}

void TelaMeusPedidos::drawTelaMeusPedidos(Telas* telaAtual) {
    // Definindo as cores da interface
    Color corAzulTopo = { 0, 188, 212, 255 };      
    Color corFundoCinza = { 225, 225, 225, 255 };  
    Color corTextoCinza = { 110, 110, 110, 255 };  
    Color corCardFundo = WHITE;                    
    Color corCardBorda = { 200, 200, 200, 255 };   
    Color corAmareloPendente = { 241, 196, 15, 255 };
    Color corAzulRetirada = { 0, 181, 204, 255 };
    Color corVerdeConcluido = { 46, 204, 113, 255 };

    //  FUNDO DA TELA BRANCO
    ClearBackground(WHITE);

    // 2. HEADER PADRÃO DO HENRIQUE (Gerencia o dropdown de conta e sair)
    desenharHeader(telaAtual);

    // 3. DESENHA O MENU LATERAL DE ACORDO COM O TIPO DE TELA/PERFIL
    // (Como você está na TelaMeusPedidos, exibe o menu correspondente)
    desenharMenuProfessor(); // Ou desenharMenuUsuario() / desenharMenuBibliotecario() conforme o tipo de usuário

    // ÁREA PRINCIPAL: MEUS PEDIDOS (à direita do menu lateral que tem largura 280) ---
    int posXConteudo = 320; // Posição X ajustada para ficar logo após o menu lateral

    // Título Principal 
    DrawText("Meus pedidos", posXConteudo, 100, 30, BLACK);
    
    // Subtítulo (Cinza claro)
    DrawText("Acompanhe o status das suas solicitações de livros", posXConteudo, 140, 16, corTextoCinza);

    // ABAS DE FILTRO (Todos | Pendentes | Aprovados)
    // Aba Todos 
    if (abaSelecionada == 0) GuiSetState(STATE_PRESSED);
    else GuiSetState(STATE_NORMAL);

    if (GuiButton((Rectangle){(float)posXConteudo, 180, 110, 40}, "Todos")) {
        abaSelecionada = 0; 
    }

    // Aba Pendentes
    if (abaSelecionada == 1) GuiSetState(STATE_PRESSED);
    else GuiSetState(STATE_NORMAL);
    
    if (GuiButton((Rectangle){(float)posXConteudo + 120, 180, 110, 40}, "Pendentes")) {
        abaSelecionada = 1;
    }

    // Aba Aprovados
    if (abaSelecionada == 2) GuiSetState(STATE_PRESSED);
    else GuiSetState(STATE_NORMAL);
    
    if (GuiButton((Rectangle){(float)posXConteudo + 240, 180, 110, 40}, "Aprovados")) {
        abaSelecionada = 2;
    }
    
    GuiSetState(STATE_NORMAL); // Restaura o estado normal dos botões


    // 4. EXIBIÇÃO DOS CONTEÚDOS BASEADA NA ABA SELECIONADA
    if (abaSelecionada == 0) {
        int posYCard = 240;
        int larguraCard = 550;
        int alturaCard = 90;

        // PEGANDO A DATA ATUAL DINAMICAMENTE
        std::string dataHoje = obterDataAtualPedidos();

        // LIVRO 1
        DrawRectangleRounded((Rectangle){(float)posXConteudo, (float)posYCard, (float)larguraCard, (float)alturaCard}, 0.1f, 4, corCardFundo);
        DrawRectangleRoundedLines((Rectangle){(float)posXConteudo, (float)posYCard, (float)larguraCard, (float)alturaCard}, 0.1f, 4, corCardBorda);
        
        DrawRectangle(posXConteudo + 15, posYCard + 12, 45, 65, LIGHTGRAY);
        DrawText("1. Dom Casmurro", posXConteudo + 75, posYCard + 12, 16, BLACK);
        DrawText("Machado de Assis", posXConteudo + 75, posYCard + 34, 14, corTextoCinza);
        DrawText(dataHoje.c_str(), posXConteudo + 75, posYCard + 56, 12, DARKGRAY);
        
        DrawRectangleRounded((Rectangle){(float)(posXConteudo + 430), (float)(posYCard + 52), 95, 24}, 0.5f, 4, corAmareloPendente);
        DrawText("Pendente", posXConteudo + 450, posYCard + 57, 10, BLACK);


        //LIVRO 2 
        posYCard += 105;
        DrawRectangleRounded((Rectangle){(float)posXConteudo, (float)posYCard, (float)larguraCard, (float)alturaCard}, 0.1f, 4, corCardFundo);
        DrawRectangleRoundedLines((Rectangle){(float)posXConteudo, (float)posYCard, (float)larguraCard, (float)alturaCard}, 0.1f, 4, corCardBorda);
        
        DrawRectangle(posXConteudo + 15, posYCard + 12, 45, 65, LIGHTGRAY);
        DrawText("2. Sapiens", posXConteudo + 75, posYCard + 12, 16, BLACK);
        DrawText("Yuval Noah Harari", posXConteudo + 75, posYCard + 34, 14, corTextoCinza);
        DrawText(dataHoje.c_str(), posXConteudo + 75, posYCard + 56, 12, DARKGRAY);
        
        DrawRectangleRounded((Rectangle){(float)(posXConteudo + 370), (float)(posYCard + 52), 155, 24}, 0.5f, 4, corAzulRetirada);
        DrawText("Disponível para retirada", posXConteudo + 382, posYCard + 57, 10, WHITE);


        //LIVRO 3
        posYCard += 105;
        DrawRectangleRounded((Rectangle){(float)posXConteudo, (float)posYCard, (float)larguraCard, (float)alturaCard}, 0.1f, 4, corCardFundo);
        DrawRectangleRoundedLines((Rectangle){(float)posXConteudo, (float)posYCard, (float)larguraCard, (float)alturaCard}, 0.1f, 4, corCardBorda);
        
        DrawRectangle(posXConteudo + 15, posYCard + 12, 45, 65, LIGHTGRAY);
        DrawText("3. O Sol é Para Todos", posXConteudo + 75, posYCard + 12, 16, BLACK);
        DrawText("Harper Lee", posXConteudo + 75, posYCard + 34, 14, corTextoCinza);
        DrawText(dataHoje.c_str(), posXConteudo + 75, posYCard + 56, 12, DARKGRAY);
        
        DrawRectangleRounded((Rectangle){(float)(posXConteudo + 430), (float)(posYCard + 52), 95, 24}, 0.5f, 4, corVerdeConcluido);
        DrawText("Concluído", posXConteudo + 452, posYCard + 57, 10, WHITE);
    }
    else if (abaSelecionada == 1) {
        DrawText("Nenhum pedido pendente no momento.", posXConteudo, 240, 16, corTextoCinza);
    }
    else if (abaSelecionada == 2) {
        DrawText("Nenhum pedido aprovado no momento.", posXConteudo, 240, 16, corTextoCinza);
    }
}