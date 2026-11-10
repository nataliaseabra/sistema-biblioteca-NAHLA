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

    // 3. MENU LATERAL (Padrão visual idêntico às outras telas do sistema)
    DrawRectangle(0, 70, 280, GetScreenHeight() - 70, WHITE);
    DrawLine(280, 70, 280, GetScreenHeight(), LIGHTGRAY);
    DrawText("NAVEGACAO", 20, 95, 15, GRAY);

    GuiSetState(STATE_NORMAL);
    if (GuiButton((Rectangle){20, 130, 240, 45}, "Inicio")) {
        // *telaAtual = TelaInicio; // Descomente e ajuste se necessário
    }
    
    GuiSetState(STATE_PRESSED); // Destaca visualmente a aba de Perfil ativa
    if (GuiButton((Rectangle){20, 185, 240, 45}, "Meu Perfil")) {
        // Já está no perfil
    }
    GuiSetState(STATE_NORMAL);

    // 4. AREA PRINCIPAL DE CONTEUDO (Alinhada a partir de X = 320)
    int posXConteudo = 320; 

    DrawText("Meu Perfil", posXConteudo, 100, 28, BLACK);
    DrawText("Gerencie suas informacoes pessoais e historico", posXConteudo, 140, 14, GRAY);

    // Verificação de segurança 
    if (usuario_logado == nullptr) {
        DrawText("Erro: Nenhum usuário logado.", posXConteudo, 190, 20, RED);
        if (GuiButton((Rectangle){(float)posXConteudo, 230, 200, 40}, "Voltar ao Login")) {
            *telaAtual = TelaLogin;
        }
        return;
    }

    /* 
       --- CARD DE INFORMAÇÕES DO USUÁRIO OCULTADO A PEDIDO ---
       Caso queira reativar no futuro, basta remover as barras de comentário.
       
       DrawRectangle(posXConteudo, 180, 550, 90, LIGHTGRAY);
       std::string textoNome = "Nome: " + usuario_logado->get_nome();
       std::string textoLogin = "Login: " + usuario_logado->get_login();
       DrawText(textoNome.c_str(), posXConteudo + 20, 200, 16, BLACK);
       DrawText(textoLogin.c_str(), posXConteudo + 20, 235, 14, DARKGRAY);
    */

    // 5. SEÇÃO HISTÓRICO DE EMPRÉSTIMO (Movida para cima, ocupando a posição anterior)
    DrawText("Historico de Emprestimos", posXConteudo, 185, 20, BLACK);

    // Obtém a lista de empréstimos diretamente do objeto usuario_logado
    std::list<Emprestimo> historico = usuario_logado->get_historico_emprestimos();

    if (historico.empty()) {
        DrawRectangle(posXConteudo, 220, 550, 50, LIGHTGRAY);
        DrawText("Nenhum emprestimo registrado no historico.", posXConteudo + 20, 238, 14, GRAY);
    } else {
        int posYCard = 220;
        int contador = 1;
        
        for (const auto& emprestimo : historico) {
            // Verificação de segurança para o ponteiro do livro
            std::string nomeLivro = "Livro desconhecido";
            if (emprestimo.livro != nullptr) {
                nomeLivro = emprestimo.livro->get_titulo();
            }

            // Desenhando em formato de card padronizado
            DrawRectangle(posXConteudo, posYCard, 550, 65, LIGHTGRAY);
            
            std::string infoTitulo = std::to_string(contador) + ". " + nomeLivro;
            std::string infoDetalhe = "ID Emprestimo: " + std::to_string(emprestimo.id_emprestimo);
            
            DrawText(infoTitulo.c_str(), posXConteudo + 20, posYCard + 12, 16, BLACK);
            DrawText(infoDetalhe.c_str(), posXConteudo + 20, posYCard + 35, 14, GRAY);

            posYCard += 75; 
            contador++;
        }
    }
}