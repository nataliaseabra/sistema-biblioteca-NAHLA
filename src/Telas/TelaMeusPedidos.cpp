#include "TelaMeusPedidos.hpp"
#include "raygui.h"
#include "raylib.h"
#include "FuncoesUteis.hpp"
#include <string>

void TelaMeusPedidos::drawTelaMeusPedidos(Telas* telaAtual) {
    // Definindo as cores da interface
    Color corAzulTopo = { 0, 188, 212, 255 };      // Azul ciano da barra superior
    Color corFundoCinza = { 225, 225, 225, 255 };  // Cinza dos botões/menu lateral
    Color corTextoCinza = { 110, 110, 110, 255 };  // Cinza do subtítulo

    //  FUNDO DA TELA BRANCO
    ClearBackground(WHITE);

    //  BARRA SUPERIOR AZUL 
    DrawRectangle(0, 0, GetScreenWidth(), 60, corAzulTopo);

    // Nome da Biblioteca à esquerda 
    DrawText(GuiIconText(ICON_LOCK_OPEN, " NAHLA — Biblioteca"), 20, 18, 20, WHITE);

    // String com o código do boneco e a setinha para baixo 
    std::string minhaConta = "\U0001F464 Minha conta \u2228";

    // Calcula o tamanho do texto para posicionar o botão perfeitamente no canto superior direito
    int larguraBotaoConta = MeasureText(minhaConta.c_str(), 16) + 30;
    int posXConta = GetScreenWidth() - larguraBotaoConta - 20;

    // Botão "Minha conta" no canto superior direito
    if (GuiButton((Rectangle){(float)posXConta, 12, (float)larguraBotaoConta, 36}, minhaConta.c_str())) {
        // Ação ao clicar em "Minha conta"
    }

    // MENU LATERAL (Lado Esquerdo)
    int larguraMenu = 260;
    
    // Botão de Início (Ajuste para a tela/seção correta do seu enum)
    if (GuiButton((Rectangle){30, 100, (float)larguraMenu, 50}, "Início")) {
        *telaAtual = TelaUsuario; // Exemplo: se "Início" leva para a tela principal do usuário
    }

    // Botão Acervo (Ajuste para a tela correspondente se houver, ou remova se for seção interna)
    if (GuiButton((Rectangle){30, 170, (float)larguraMenu, 50}, "Acervo")) {
        // *telaAtual = ...; // Defina para qual tela do enum `Telas` o Acervo aponta
    }

    // Botão Pedidos 
    GuiSetState(STATE_PRESSED); 
    GuiButton((Rectangle){30, 240, (float)larguraMenu, 50}, "Pedidos");
    GuiSetState(STATE_NORMAL);  


    // ÁREA PRINCIPAL: MEUS PEDIDOS (à direita)
    int posXConteudo = 330; // Posição X onde começa o painel de pedidos à direita do menu

    // Título Principal 
    DrawText("Meus pedidos", posXConteudo, 100, 30, BLACK);
    
    // Subtítulo (Cinza claro)
    DrawText("Acompanhe o status das suas solicitações de livros", posXConteudo, 140, 16, corTextoCinza);

    // ABAS DE FILTRO (Todos | Pendentes | Aprovados) 
    GuiSetState(STATE_NORMAL);
    GuiButton((Rectangle){(float)posXConteudo, 190, 110, 40}, "Todos");
    
    // Aba 2: Pendentes
    GuiButton((Rectangle){(float)posXConteudo + 120, 190, 110, 40}, "Pendentes");

    // Aba 3: Aprovados
    GuiButton((Rectangle){(float)posXConteudo + 240, 190, 110, 40}, "Aprovados");
}