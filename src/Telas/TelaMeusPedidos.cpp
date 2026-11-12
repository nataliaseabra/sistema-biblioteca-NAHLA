#include "TelaMeusPedidos.hpp"
#include "raygui.h"
#include "raylib.h"
#include "FuncoesUteis.hpp"
#include "Usuario.hpp"
#include "Funcionario_Premium.hpp" //Buscar dados referente a essa pasta
#include <vector>
#include <string>
#include <ctime>   // Necessária para pegar a data e hora do sistema


// Variavel para controlar qual aba de filtro esta ativa (0 = Todos, 1 = Recusado, 2 = Aprovados, 3 = Concluido, 4 = Finalizado)
// (0 = Todos, 1 = Recusado, 2 = Aprovados, 3 = Concluído, 4 = Finalizado)
static int abaSelecionada = 0;


// Funcao auxiliar para pegar a data atual do computador formatada
//std::string obterDataAtualPedidos() {
    //std::time_t agora = std::time(nullptr);
    //std::tm* tempoLocal = std::localtime(&agora);

    //const char* meses[] = { "Jan", "Fev", "Mar", "Abr", "Mai", "Jun", "Jul", "Ago", "Set", "Out", "Nov", "Dez" };
    
    //int dia = tempoLocal->tm_mday;
    //const char* mesStr = meses[tempoLocal->tm_mon];
    //int ano = tempoLocal->tm_year + 1900;

    //return "Pedido em " + std::to_string(dia) + " " + mesStr + " " + std::to_string(ano);


void TelaMeusPedidos::drawTelaMeusPedidos(Telas* telaAtual, Usuario* usuario_logado) {
    // 1. FUNDO DA TELA BRANCO
    ClearBackground(WHITE);

    // 2. HEADER PADRAO DO SISTEMA
   // desenharHeader(telaAtual);

    // 3. MENU LATERAL
    
 //   desenharMenuProfessor(); 

    //DrawRectangle(0, 70, 280, GetScreenHeight() - 70, WHITE);
    //DrawLine(280, 70, 280, GetScreenHeight(), LIGHTGRAY);

    //GuiSetState(STATE_NORMAL);
    //GuiButton((Rectangle){20, 110, 240, 45}, "Inicio");
    //GuiButton((Rectangle){20, 170, 240, 45}, "Acervo");

    //GuiSetState(STATE_PRESSED);
    //GuiButton((Rectangle){20, 230, 240, 45}, "Pedidos");
    //GuiSetState(STATE_NORMAL);

    // 4. AREA PRINCIPAL DE CONTEUDO
    int posXConteudo = 320;
    int margemDireita = 40; 
    int larguraDisponivel = GetScreenWidth() - posXConteudo - margemDireita;//adicionado essa parte 

    DrawText("Meus pedidos", posXConteudo, 100, 28, BLACK);
    DrawText("Acompanhe o status das suas solicitacoes de livros", posXConteudo, 140, 14, GRAY);

    // ABAS DE FILTRO (Distribuídas uniformemente preenchendo o espaço à direita)

    int qtdBotoes = 5;//adicionado essa parte
    int espacamentoBotoes = 12;//adicionado essa parte
    int larguraBotao = (larguraDisponivel - (espacamentoBotoes * (qtdBotoes - 1))) / qtdBotoes;
    int alturaBotao = 45;//adicionado essa parte
    int posYBotoes = 175;//adicionado essa parte

    GuiSetStyle(DEFAULT, TEXT_SIZE, 14);

    // Botão 0: Todos
    if (abaSelecionada == 0) GuiSetState(STATE_PRESSED); else GuiSetState(STATE_NORMAL);
    if (GuiButton((Rectangle){(float)posXConteudo + (0 * (larguraBotao + espacamentoBotoes)), (float)posYBotoes, (float)larguraBotao, (float)alturaBotao}, "Todos")) { abaSelecionada = 0; }

    // Botão 1: Recusado
    if (abaSelecionada == 1) GuiSetState(STATE_PRESSED); else GuiSetState(STATE_NORMAL);
    if (GuiButton((Rectangle){(float)posXConteudo + (1 * (larguraBotao + espacamentoBotoes)), (float)posYBotoes, (float)larguraBotao, (float)alturaBotao}, "Recusado")) { abaSelecionada = 1; }

    // Botão 2: Aprovados
    if (abaSelecionada == 2) GuiSetState(STATE_PRESSED); else GuiSetState(STATE_NORMAL);
    if (GuiButton((Rectangle){(float)posXConteudo + (2 * (larguraBotao + espacamentoBotoes)), (float)posYBotoes, (float)larguraBotao, (float)alturaBotao}, "Aprovados")) { abaSelecionada = 2; }

    // Botão 3: Concluído
    if (abaSelecionada == 3) GuiSetState(STATE_PRESSED); else GuiSetState(STATE_NORMAL);
    if (GuiButton((Rectangle){(float)posXConteudo + (3 * (larguraBotao + espacamentoBotoes)), (float)posYBotoes, (float)larguraBotao, (float)alturaBotao}, "Concluído")) { abaSelecionada = 3; }

    // Botão 4: Finalizado
    if (abaSelecionada == 4) GuiSetState(STATE_PRESSED); else GuiSetState(STATE_NORMAL);
    if (GuiButton((Rectangle){(float)posXConteudo + (4 * (larguraBotao + espacamentoBotoes)), (float)posYBotoes, (float)larguraBotao, (float)alturaBotao}, "Finalizado")) { abaSelecionada = 4; }

    GuiSetState(STATE_NORMAL);
    
  
    // 5. CONTEUDO DINAMICO PERCORRENDO O VETOR DO FUNCIONÁRIO PREMIUM
    Funcionario_Premium* func = dynamic_cast<Funcionario_Premium*>(usuario_logado);
    
    if (func != nullptr) {
        // Obtém o vetor de pedidos reais vindos direto da classe Funcionario_Premium
        const std::vector<SolicitacaoCompra>& listaPedidos = func->get_pedidos_realizados();
        int posYCard = 240; 
        int alturaCard = 105; 
        int espacamentoCard = 15; 
        int contadorExibido = 0;

        // Percorre todos os pedidos do vetor do funcionário
        for (const auto& pedido : listaPedidos) {
            std::string statusPedido = pedido.status; 

            // Filtra se o pedido deve aparecer na aba atual
            bool deveExibir = false;
            if (abaSelecionada == 0) {
                deveExibir = true; 
            } else if (abaSelecionada == 1 && statusPedido == "Recusado") {
                deveExibir = true;
            } else if (abaSelecionada == 2 && statusPedido == "Aprovado") {
                deveExibir = true;
            } else if (abaSelecionada == 3 && (statusPedido == "Concluido" || statusPedido == "Concluído" || statusPedido == "concluido")) {
                deveExibir = true;
            } else if (abaSelecionada == 4 && (statusPedido == "Finalizado" || statusPedido == "finalizado")) {
                deveExibir = true;
            }

            // Se corresponder à aba selecionada, desenha o card expandido ocupando toda a largura útil
            if (deveExibir) {
                // Verificam se os campos de justificativa do pedido (o motivo da recusa ou o motivo de não ter sido concluído) contêm algum texto preenchido.
                bool temMotivoRecusa = !pedido.motivo_pedido_recusado.empty();
                bool temMotivoNaoConcluido = !pedido.motivo_pedido_nao_concluido.empty();
                
                int alturaCard = 105;
                if (temMotivoRecusa || temMotivoNaoConcluido) {
                    alturaCard = 135; // Altura maior para acomodar o texto do motivo
                }

                // Define a cor de fundo do card com base no status para dar um feedback visual melhor
                Color corCard = LIGHTGRAY;

                if (statusPedido == "Aprovado") {
                    corCard = (Color){220, 235, 255, 255}; // Azul claro
                } 
                else if (statusPedido == "Recusado") {
                    corCard = (Color){230, 230, 230, 255}; // Cinza um pouco mais escuro/neutro
                } 
                else if (statusPedido == "Concluído") {
                    corCard = (Color){200, 220, 245, 255}; // Um azul um pouco mais destacado para concluído
                } 
                else if (statusPedido == "Finalizado") {
                    corCard = (Color){240, 240, 240, 255}; // Cinza claro padrão
                }
                DrawRectangle(posXConteudo, posYCard, larguraDisponivel, alturaCard, corCard);
                
                // Título do livro e ID/Número do pedido
                std::string tituloTexto = std::to_string(contadorExibido + 1) + ". " + pedido.livro.get_titulo();
                DrawText(tituloTexto.c_str(), posXConteudo + 20, posYCard + 18, 20, BLACK);
                
                // Autor do livro
                std::string autorTexto = "Autor: " + pedido.livro.get_autor();
                DrawText(autorTexto.c_str(), posXConteudo + 20, posYCard + 48, 16, DARKGRAY);
                
                // Exibe o status atual do pedido
                std::string statusTexto = "Status: " + pedido.status;
                DrawText(statusTexto.c_str(), posXConteudo + 20, posYCard + 75, 14, GRAY);

                // Exibe os motivos caso existam preenchidos no objeto
                if (temMotivoRecusa) {
                    std::string motivoTexto = "Motivo da recusa: " + pedido.motivo_pedido_recusado;
                    DrawText(motivoTexto.c_str(), posXConteudo + 20, posYCard + 95, 14, RED);
                } 
                else if (temMotivoNaoConcluido) {
                    std::string motivoTexto = "Motivo não concluído: " + pedido.motivo_pedido_nao_concluido;
                    DrawText(motivoTexto.c_str(), posXConteudo + 20, posYCard + 95, 14, DARKORANGE);
                }
                
                posYCard += alturaCard + espacamentoCard;
                contadorExibido++;
            }
        }

        // Se nenhum pedido foi encontrado para a aba ativa, mostra uma mensagem amigável
        if (contadorExibido == 0) {
            DrawText("Nenhum pedido encontrado nesta categoria.", posXConteudo, 250, 18, GRAY);
        }

    } else {
        DrawText("Usuário não possui permissão de funcionário premium.", posXConteudo, 250, 16, GRAY);
    }
}
    


    
    //if (abaSelecionada == 0) {
    //   int posYCard = 245;
    //   std::string dataHoje = obterDataAtualPedidos();

        // CARD 1
       // DrawRectangle(posXConteudo, posYCard, 550, 85, LIGHTGRAY);
        //DrawText("1. Dom Casmurro", posXConteudo + 75, posYCard + 12, 16, BLACK);
         //DrawText("Machado de Assis", posXConteudo + 75, posYCard + 32, 14, GRAY);
         //DrawText(dataHoje.c_str(), posXConteudo + 75, posYCard + 54, 12, DARKGRAY);

        // CARD 2
         //posYCard += 95;
         //DrawRectangle(posXConteudo, posYCard, 550, 85, LIGHTGRAY);
         //DrawText("2. Princípios e Práticas de Programação com C++", posXConteudo + 75, posYCard + 12, 16, BLACK);
         //DrawText("Bjarne Stroustrup", posXConteudo + 75, posYCard + 32, 14, GRAY);
         //DrawText(dataHoje.c_str(), posXConteudo + 75, posYCard + 54, 12, DARKGRAY);

        // Card 3
         //posYCard += 95;
         //DrawRectangle(posXConteudo, posYCard, 550, 85, LIGHTGRAY);
         //DrawText("3. Um curso de Geometria Analítica e Álgebra Linear", posXConteudo + 75, posYCard + 12, 16, BLACK);
         //DrawText("Reginaldo J. Santos", posXConteudo + 75, posYCard + 32, 14, GRAY);
         //DrawText(dataHoje.c_str(), posXConteudo + 75, posYCard + 54, 12, DARKGRAY);

        // Card 4
        //posYCard += 95;
         //DrawRectangle(posXConteudo, posYCard, 550, 85, LIGHTGRAY);
         //DrawText("4. Engenharia de Software Moderna", posXConteudo + 75, posYCard + 12, 16, BLACK);
         //DrawText("Marco Tulio Valente", posXConteudo + 75, posYCard + 32, 14, GRAY);
         //DrawText(dataHoje.c_str(), posXConteudo + 75, posYCard + 54, 12, DARKGRAY);

        // Card 5
         //posYCard += 95;
         //DrawRectangle(posXConteudo, posYCard, 550, 85, LIGHTGRAY);
         //DrawText("5. Mindful Stress", posXConteudo + 75, posYCard + 12, 16, BLACK);
         //DrawText("Melanie Greenberg", posXConteudo + 75, posYCard + 32, 14, GRAY);
         //DrawText(dataHoje.c_str(), posXConteudo + 75, posYCard + 54, 12, DARKGRAY);
     //}
     //else if (abaSelecionada == 1) {
         //DrawText("Nenhum pedido recusado no momento.", posXConteudo, 250, 16, GRAY);
     //}
     //else if (abaSelecionada == 2) {
         //DrawText("Nenhum pedido aprovado no momento.", posXConteudo, 250, 16, GRAY);
     //}
     //else if (abaSelecionada == 3) {
         //DrawText("Nenhum pedido concluído no momento.", posXConteudo, 250, 16, GRAY);
     //}
     //else if (abaSelecionada == 4) {
         //DrawText("Nenhum pedido finalizado no momento.", posXConteudo, 250, 16, GRAY);
     // //}
