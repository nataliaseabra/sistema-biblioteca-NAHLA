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
        70, 30, DARKBLUE
    );

    // Verificação de segurança caso o usuário venha nulo
    if (usuario_logado == nullptr) {
        DrawText("Erro: Nenhum usuário logado.", 100, 150, 20, RED);
        if (GuiButton((Rectangle){100, 200, 200, 40}, "Voltar ao Login")) {
            *telaAtual = TelaLogin; // Ajuste conforme a tela de login do grupo
        }
        return;
    }

    // Exibindo Nome e Login obtidos diretamente dos métodos da classe Usuario
    std::string textoNome = "Nome: " + usuario_logado->get_nome();
    std::string textoLogin = "Login: " + usuario_logado->get_login();

    DrawText(textoNome.c_str(), 100, 160, 20, BLACK);
    DrawText(textoLogin.c_str(), 100, 200, 20, BLACK);

    // Seção Histórico de Livros
    DrawText(
        "Historico de livros",
        100, 260, 22, DARKBLUE
    );
    
    DrawText(
        "(Quais livros ja pegou na vida na biblioteca, vai acessar atraves do historico emprestimo)",
        100, 290, 14, GRAY
    );

    // Botão para acessar o histórico de empréstimos
    if (GuiButton((Rectangle){100, 330, 300, 40}, "Ver Historico de Emprestimos")) {
        // Redireciona para a tela de empréstimos já criada pela Leticia
        *telaAtual = TelaMeusEmprestimos; // Substitua pelo nome exato do enum correspondente no seu projeto
    }

    // Botão Sair (Deseja sair da conta? Volta pra login)
    if (GuiButton((Rectangle){100, 390, 300, 40}, "Sair (Voltar para o Login)")) {
        // Retorna para a tela de login
        *telaAtual = TelaLogin; // Substitua pelo nome exato do enum da tela de login
    }
}