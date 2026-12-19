#include "TelaMeusPedidos.hpp"
#include "raygui.h"
#include "raylib.h"
#include "FuncoesUteis.hpp"
#include "Usuario.hpp"
#include "Funcionario_Premium.hpp"
#include "Gerenciador_Pedidos.hpp"
#include <vector>
#include <string>
#include <ctime>

static int abaSelecionada = 0;

void TelaMeusPedidos::drawTelaMeusPedidos(Telas* telaAtual, Usuario* usuario_logado) {
    ClearBackground(WHITE);

    int posXConteudo = 320;
    int margemDireita = 40;
    int larguraDisponivel = GetScreenWidth() - posXConteudo - margemDireita;

    DrawText("Meus pedidos", posXConteudo, 100, 28, DARKBLUE);
    DrawText("Acompanhe o status das suas solicitacoes de livros", posXConteudo, 140, 14, GRAY);

    int qtdBotoes = 5;
    int espacamentoBotoes = 12;
    int larguraBotao = (larguraDisponivel - (espacamentoBotoes * (qtdBotoes - 1))) / qtdBotoes;
    int alturaBotao = 45;
    int posYBotoes = 175;

    GuiSetStyle(DEFAULT, TEXT_SIZE, 14);

    if (abaSelecionada == 0) {
        GuiSetState(STATE_PRESSED);
    }
    else {
        GuiSetState(STATE_NORMAL);
    }
    if (GuiButton((Rectangle){
        (float)posXConteudo + (0 * (larguraBotao + espacamentoBotoes)),
        (float)posYBotoes,
        (float)larguraBotao,
        (float)alturaBotao}, "Todos")) {
        abaSelecionada = 0;
    }

    if (abaSelecionada == 1) {
        GuiSetState(STATE_PRESSED);
    }
    else {
        GuiSetState(STATE_NORMAL);
    }
    if (GuiButton((Rectangle){
        (float)posXConteudo + (1 * (larguraBotao + espacamentoBotoes)),
        (float)posYBotoes,
        (float)larguraBotao,
        (float)alturaBotao}, "Recusado")) {
        abaSelecionada = 1;
    }

    if (abaSelecionada == 2) {
        GuiSetState(STATE_PRESSED);
    }
    else {
        GuiSetState(STATE_NORMAL);
    }
    if (GuiButton((Rectangle){
        (float)posXConteudo + (2 * (larguraBotao + espacamentoBotoes)),
        (float)posYBotoes,
        (float)larguraBotao,
        (float)alturaBotao}, "Aprovados")) {
        abaSelecionada = 2;
    }

    if (abaSelecionada == 3) {
        GuiSetState(STATE_PRESSED);
    }
    else {
        GuiSetState(STATE_NORMAL);
    }
    if (GuiButton((Rectangle){
        (float)posXConteudo + (3 * (larguraBotao + espacamentoBotoes)),
        (float)posYBotoes,
        (float)larguraBotao,
        (float)alturaBotao}, "Concluído")) {
        abaSelecionada = 3;
    }

    if (abaSelecionada == 4) {
        GuiSetState(STATE_PRESSED);
    }
    else {
        GuiSetState(STATE_NORMAL);
    }
    if (GuiButton((Rectangle){
        (float)posXConteudo + (4 * (larguraBotao + espacamentoBotoes)),
        (float)posYBotoes,
        (float)larguraBotao,
        (float)alturaBotao}, "Finalizado")) {
        abaSelecionada = 4;
    }

    GuiSetState(STATE_NORMAL);

    Funcionario_Premium* func = dynamic_cast<Funcionario_Premium*>(usuario_logado);

    if (func != nullptr) {
        const std::vector<SolicitacaoCompra>& listaPedidos = Gerenciador_Pedidos::get_pedidos_globais();
        int posYCard = 240;
        int alturaCard = 105;
        int espacamentoCard = 15;
        int contadorExibido = 0;

        for (const auto& pedido : listaPedidos) {
            if (pedido.login_dono != func->get_login()) {
                continue;
            }

            std::string statusPedido = pedido.status;

            bool deveExibir = false;
            if (abaSelecionada == 0) {
                deveExibir = true;
            }
            else if (abaSelecionada == 1 && statusPedido == "Recusado") {
                deveExibir = true;
            }
            else if (abaSelecionada == 2 && statusPedido == "Aprovado") {
                deveExibir = true;
            }
            else if (abaSelecionada == 3 && statusPedido == "Concluido") {
                deveExibir = true;
            }
            else if (abaSelecionada == 4 && (statusPedido == "Finalizado" ||
                                             statusPedido == "finalizado" ||
                                             statusPedido == "Encerrado" ||
                                             statusPedido == "encerrado")) {
                deveExibir = true;
            }

            if (deveExibir) {
                bool temMotivoRecusa = !pedido.motivo_pedido_recusado.empty();
                bool temMotivoNaoConcluido = !pedido.motivo_pedido_nao_concluido.empty();

                int alturaCard = 105;
                if (temMotivoRecusa || temMotivoNaoConcluido) {
                    alturaCard = 135;
                }

                Color corCard = LIGHTGRAY;
                if (statusPedido == "Aprovado" ||
                    statusPedido == "aprovado" ||
                    statusPedido == "Concluído" ||
                    statusPedido == "Concluido" ||
                    statusPedido == "concluido") {
                    corCard = (Color){220, 235, 255, 255};
                }

                DrawRectangle(posXConteudo, posYCard, larguraDisponivel, alturaCard, corCard);

                std::string tituloTexto = std::to_string(contadorExibido + 1) + ". " + pedido.livro.get_titulo();
                DrawText(tituloTexto.c_str(), posXConteudo + 20, posYCard + 18, 20, BLACK);

                std::string autorTexto = "Autor: " + pedido.livro.get_autor();
                DrawText(autorTexto.c_str(), posXConteudo + 20, posYCard + 48, 16, DARKGRAY);

                std::string statusTexto = "Status: " + pedido.status;
                DrawText(statusTexto.c_str(), posXConteudo + 20, posYCard + 75, 14, GRAY);

                if (temMotivoRecusa) {
                    std::string motivoTexto = "Motivo da recusa: " + pedido.motivo_pedido_recusado;
                    DrawText(motivoTexto.c_str(), posXConteudo + 20, posYCard + 95, 14, RED);
                }
                else if (temMotivoNaoConcluido) {
                    std::string motivoTexto = "Motivo não concluído: " + pedido.motivo_pedido_nao_concluido;
                    DrawText(motivoTexto.c_str(), posXConteudo + 20, posYCard + 95, 14, ORANGE);
                }

                posYCard += alturaCard + espacamentoCard;
                contadorExibido++;
            }
        }

        if (contadorExibido == 0) {
            DrawText("Nenhum pedido encontrado nesta categoria.", posXConteudo, 250, 18, GRAY);
        }
    }
    else {
        DrawText("Usuário não possui permissão de funcionário premium.", posXConteudo, 250, 16, GRAY);
    }
}