#include "TelaMeusPedidos.hpp"
#include "raygui.h"
#include "raylib.h"
#include "FuncoesUteis.hpp"
#include "Usuario.hpp"
#include "Funcionario_Premium.hpp" //Buscar dados referente a essa pasta
#include <string>
#include <ctime>   // Necessária para pegar a data e hora do sistema


// Variavel para controlar qual aba de filtro esta ativa (0 = Todos, 1 = Recusado, 2 = Aprovados, 3 = Concluido, 4 = Finalizado)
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

    DrawText("Meus pedidos", posXConteudo, 100, 28, BLACK);
    DrawText("Acompanhe o status das suas solicitacoes de livros", posXConteudo, 140, 14, GRAY);

    // ABAS DE FILTRO
    if (abaSelecionada == 0) GuiSetState(STATE_PRESSED); else GuiSetState(STATE_NORMAL);
    if (GuiButton((Rectangle){(float)posXConteudo, 185, 90, 35}, "Todos")) { abaSelecionada = 0; }

    if (abaSelecionada == 1) GuiSetState(STATE_PRESSED); else GuiSetState(STATE_NORMAL);
    if (GuiButton((Rectangle){(float)posXConteudo + 95, 185, 90, 35}, "Recusado")) { abaSelecionada = 1; }

    if (abaSelecionada == 2) GuiSetState(STATE_PRESSED); else GuiSetState(STATE_NORMAL);
    if (GuiButton((Rectangle){(float)posXConteudo + 190, 185, 90, 35}, "Aprovados")) { abaSelecionada = 2; }

    if (abaSelecionada == 3) GuiSetState(STATE_PRESSED); else GuiSetState(STATE_NORMAL);
    if (GuiButton((Rectangle){(float)posXConteudo + 285, 185, 90, 35}, "Concluído")) { abaSelecionada = 3; }

    if (abaSelecionada == 4) GuiSetState(STATE_PRESSED); else GuiSetState(STATE_NORMAL);
    if (GuiButton((Rectangle){(float)posXConteudo + 380, 185, 90, 35}, "Finalizado")) { abaSelecionada = 4; }

    GuiSetState(STATE_NORMAL);
    
  

    // 5. CONTEUDO DINAMICO PERCORRENDO O VETOR DO FUNCIONÁRIO PREMIUM

    Funcionario_Premium* func = dynamic_cast<Funcionario_Premium*>(usuario_logado); //Percorre o vetor do Funcionario Premium
    
    if (func != nullptr) {
        const std::vector<SolicitacaoCompra>& listaPedidos = func->get_pedidos_realizados();
        int posYCard = 245;
        int contadorExibido = 0;

        // Percorre todos os pedidos do vetor do funcionário
        for (const auto& pedido : listaPedidos) {
            std::string statusPedido = pedido.status; 

            // Filtra se o pedido deve aparecer na aba atual
            bool deveExibir = false;
            if (abaSelecionada == 0) {
                deveExibir = true; // Aba Todos exibe tudo
            } else if (abaSelecionada == 1 && statusPedido == "Recusado") {
                deveExibir = true;
            } else if (abaSelecionada == 2 && statusPedido == "Aprovado") {
                deveExibir = true;
            } else if (abaSelecionada == 3 && statusPedido == "Concluído") {
                deveExibir = true;
            } else if (abaSelecionada == 4 && statusPedido == "Finalizado") {
                deveExibir = true;
            }

            // Se corresponder à aba selecionada, desenha o card na tela
            if (deveExibir) {
                DrawRectangle(posXConteudo, posYCard, 550, 85, LIGHTGRAY);
                
                
                std::string tituloTexto = std::to_string(contadorExibido + 1) + ". " + pedido.livro.get_titulo();
                DrawText(tituloTexto.c_str(), posXConteudo + 75, posYCard + 12, 16, BLACK);
                
                std::string autorTexto = pedido.livro.get_autor();
                DrawText(autorTexto.c_str(), posXConteudo + 75, posYCard + 32, 14, GRAY);
                
                std::string dataTexto = obterDataAtualPedidos(); 
                DrawText(dataTexto.c_str(), posXConteudo + 75, posYCard + 54, 12, DARKGRAY);

                posYCard += 95;
                contadorExibido++;
            }
        }

        // Se nenhum pedido foi encontrado para a aba ativa, mostra uma mensagem
        if (contadorExibido == 0) {
            DrawText("Nenhum pedido encontrado nesta categoria.", posXConteudo, 250, 16, GRAY);
        }


    } else {
        //DrawText("Nenhum pedido cadastrado.", posXConteudo, 250, 16, GRAY);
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
