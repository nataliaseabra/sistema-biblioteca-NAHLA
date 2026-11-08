#include "TelaMeuPerfil.hpp"
#include "Usuario.hpp"
#include <string>
#include "raygui.h"
#include "raylib.h"

void TelaMeuPerfil::drawTelaMeuPerfil(Telas* telaAtual, Usuario* usuario_logado) {
    ClearBackground(RAYWHITE);

    // Título Principal
    DrawText(
        "Tela Meu Perfil",
        ajustarx(MeasureText("Tela Meu Perfil", 30)),
        40, 30, DARKBLUE
    );

    // Verificação de segurança 
    if (usuario_logado == nullptr) {
        DrawText("Erro: Nenhum usuário logado.", 100, 100, 20, RED);
        if (GuiButton((Rectangle){100, 140, 200, 40}, "Voltar ao Login")) {
            *telaAtual = TelaLogin; // Ajuste conforme a tela de login do grupo
        }
        return;
    }

    // Exibindo Nome e Login obtidos diretamente dos métodos da classe Usuario
    std::string textoNome = "Nome: " + usuario_logado->get_nome();
    std::string textoLogin = "Login: " + usuario_logado->get_login();

    DrawText(textoNome.c_str(), 100, 90, 18, BLACK);
    DrawText(textoLogin.c_str(), 100, 120, 18, BLACK);

    // Seção Histórico de Empréstimo (Percorre a lista do usuário)
    DrawText("Historico de Emprestimos:", 100, 165, 20, DARKBLUE);

    // Obtém a lista de empréstimos diretamente do objeto usuario_logado
    std::list<Emprestimo> historico = usuario_logado->get_historico_emprestimos();

    if (historico.empty()) {
        DrawText("Nenhum emprestimo registrado no historico.", 100, 195, 14, GRAY);
    } else {
        int posY = 195;
        for (const auto& emprestimo : historico) {
            
            // Verificação de segurança para garantir que o ponteiro do livro não é nulo
            std::string nomeLivro = "Livro desconhecido";
            if (emprestimo.livro != nullptr) {
                nomeLivro = emprestimo.livro->get_titulo(); // Puxa o título diretamente da classe Livro
            }

            // Monta o texto que vai aparecer na tela
            std::string info = "- ID Emprestimo: " + std::to_string(emprestimo.id_emprestimo) + " | " + nomeLivro;
            
            DrawText(info.c_str(), 100, (float)posY, 14, BLACK);
            posY += 25; // Desce a linha para o próximo item sem sobrepor
        }
    }

 
    // Botão Sair (Voltar para o Login)
    
    if (GuiButton((Rectangle){100, 480, 250, 40}, "Sair (Voltar para o Login)")) {
        *telaAtual = TelaLogin;
    }
}