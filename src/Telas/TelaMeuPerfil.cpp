#include "TelaMeuPerfil.hpp"
#include "Usuario.hpp"
#include <string>
#include "raygui.h"
#include "raylib.h"
#include "FuncoesUteis.hpp"

void TelaMeuPerfil::drawTelaMeuPerfil(Telas* telaAtual, Usuario* usuario_logado) {
    // 1. FUNDO DA TELA BRANCO
    ClearBackground(WHITE);

    // 2. HEADER PADRAO DO SISTEMA
    desenharHeader(telaAtual);

    // 3. MENU LATERAL (Largura aumentada para 300 para acomodar os botões maiores)
    int larguraMenu = 300;
    DrawRectangle(0, 70, larguraMenu, GetScreenHeight() - 70, WHITE);
    DrawLine(larguraMenu, 70, larguraMenu, GetScreenHeight(), LIGHTGRAY);
    
    // Título "NAVEGACAO" com tamanho maior
    DrawText("NAVEGAÇAO", 20, 95, 18, GRAY);

    // Aumenta o tamanho da fonte padrão do Raygui para os botões do menu ficarem com textos maiores
    GuiSetStyle(DEFAULT, TEXT_SIZE, 16);

    // Botões de navegação maiores (Largura 260 e Altura 55)
    int larguraBotaoMenu = 260;
    int alturaBotaoMenu = 55;

    GuiSetState(STATE_NORMAL);
    if (GuiButton((Rectangle){20, 135, (float)larguraBotaoMenu, (float)alturaBotaoMenu}, "Inicio")) {
        // *telaAtual = TelaInicio; // Descomente e ajuste se necessário
    }
    
    GuiSetState(STATE_PRESSED); // Destaca visualmente a aba de Perfil ativa
    if (GuiButton((Rectangle){20, 205, (float)larguraBotaoMenu, (float)alturaBotaoMenu}, "Meu Perfil")) {
        // Já está no perfil
    }
    GuiSetState(STATE_NORMAL);

    // 4. AREA PRINCIPAL DE CONTEUDO (Ajustada para acompanhar o novo menu de 300px + respiro)
    int posXConteudo = 340; 
    int margemDireita = 40; 
    int larguraDisponivel = GetScreenWidth() - posXConteudo - margemDireita;

    // Títulos principais com tamanhos bem maiores
    DrawText("Meu Perfil", posXConteudo, 95, 38, BLACK);
    DrawText("Gerencie suas informações pessoais e histórico", posXConteudo, 142, 18, GRAY);

    // Verificação de segurança 
    if (usuario_logado == nullptr) {
        DrawText("Erro: Nenhum usuário logado.", posXConteudo, 190, 22, RED);
        if (GuiButton((Rectangle){(float)posXConteudo, 230, 220, 45}, "Voltar ao Login")) {
            *telaAtual = TelaLogin;
        }
        return;
    }

    // 5. SEÇÃO HISTÓRICO DE EMPRÉSTIMO
    DrawText("Histórico de Empréstimos", posXConteudo, 195, 26, BLACK);

    // Obtém a lista de empréstimos diretamente do objeto usuario_logado
    std::list<Emprestimo> historico = usuario_logado->get_historico_emprestimos();

    if (historico.empty()) {
        DrawRectangle(posXConteudo, 240, larguraDisponivel, 65, LIGHTGRAY);
        DrawText("Nenhum emprestimo registrado no historico.", posXConteudo + 25, 262, 18, GRAY);
    } else {
        int posYCard = 240;
        int alturaCard = 85;
        int espacamentoCard = 15;
        int contador = 1;
        
        for (const auto& emprestimo : historico) {
            // Verificação de segurança para o ponteiro do livro
            std::string nomeLivro = "Livro desconhecido";
            if (emprestimo.livro != nullptr) {
                nomeLivro = emprestimo.livro->get_titulo();
            }

            // Desenhando em formato de card expandido ocupando toda a largura útil
            DrawRectangle(posXConteudo, posYCard, larguraDisponivel, alturaCard, LIGHTGRAY);
            
            std::string infoTitulo = std::to_string(contador) + ". " + nomeLivro;
            std::string infoDetalhe = "ID Emprestimo: " + std::to_string(emprestimo.id_emprestimo);
            
            DrawText(infoTitulo.c_str(), posXConteudo + 25, posYCard + 18, 20, BLACK);
            DrawText(infoDetalhe.c_str(), posXConteudo + 25, posYCard + 48, 16, DARKGRAY);

            posYCard += alturaCard + espacamentoCard; 
            contador++;
        }
    }
}