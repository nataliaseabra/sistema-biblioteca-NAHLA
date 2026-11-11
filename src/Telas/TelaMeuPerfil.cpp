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
    //desenharHeader(telaAtual);

     //3. MENU LATERAL (Largura aumentada para 300 para acomodar os botões maiores)
    //int larguraMenu = 300;
    //DrawRectangle(0, 70, larguraMenu, GetScreenHeight() - 70, WHITE);
    //DrawLine(larguraMenu, 70, larguraMenu, GetScreenHeight(), LIGHTGRAY);
    
     //Título "NAVEGACAO" com tamanho maior
    //DrawText("NAVEGAÇAO", 20, 95, 18, GRAY);

    //Aumenta o tamanho da fonte padrão do Raygui para os botões do menu ficarem com textos maiores
    //GuiSetStyle(DEFAULT, TEXT_SIZE, 16);

    // Botões de navegação maiores (Largura 260 e Altura 55)
    //int larguraBotaoMenu = 260;
    //int alturaBotaoMenu = 55;

    //GuiSetState(STATE_NORMAL);
    //if (GuiButton((Rectangle){20, 135, (float)larguraBotaoMenu, (float)alturaBotaoMenu}, "Inicio")) {
    // *telaAtual = TelaInicio; // Descomente e ajuste se necessário
    //}
    
    //GuiSetState(STATE_PRESSED); // Destaca visualmente a aba de Perfil ativa
    //if (GuiButton((Rectangle){20, 205, (float)larguraBotaoMenu, (float)alturaBotaoMenu}, "Meu Perfil")) {
        // Já está no perfil
    //}
    //GuiSetState(STATE_NORMAL);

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

    int posYUltimoElemento = 240;//adicionado essa linha, utilizada para que o botão "voltar" saiba onde deve ser desenhado

    if (historico.empty()) {
        std::string mensagemVazio = "Nenhum emprestimo registrado no historico.";
        int tamanhoTexto = 18; // Tamanho da fonte usado no texto

        // Mede a largura exata que o texto ocupa em pixels
        int larguraTexto = MeasureText(mensagemVazio.c_str(), tamanhoTexto);
        
        // Adiciona uma margem de respiro nas laterais dentro do quadrado (ex: 20 pixels para cada lado)
        int larguraRetangulo = larguraTexto + 40; 
        int alturaRetangulo = 45; // Altura menor e mais elegante


        // Desenha o retângulo cinza ajustado ao tamanho do texto
        DrawRectangle(posXConteudo, 240, larguraRetangulo, alturaRetangulo, LIGHTGRAY);

        // Desenha o texto centralizado verticalmente dentro do novo retângulo
        DrawText(mensagemVazio.c_str(), posXConteudo + 20, 240 + (alturaRetangulo - tamanhoTexto) / 2, tamanhoTexto, GRAY);
       
        posYUltimoElemento = 240 + alturaRetangulo; // Atualiza a posição para o botão "Voltar" respeitar o novo tamanho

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

        posYUltimoElemento = posYCard; //responsável por atualizar a posição vertical de referência com base em onde o último card de empréstimo terminou de ser desenhado na tela.
    }

    // 6. BOTÃO "VOLTAR" CENTRALIZADO NA PÁGINA
    // Definimos o tamanho do botão
    //float larguraBotaoVoltar = 200.0f;
    //float alturaBotaoVoltar = 45.0f;
    
    // Calculamos a posição X para centralizá-lo exatamente no meio da área útil de conteúdo
    //float posXBotaoVoltar = posXConteudo + (larguraDisponivel - larguraBotaoVoltar) / 2.0f;
    
    // Posicionamos o botão logo abaixo do histórico (com uma margem de 30 pixels de respiro)
    //float posYBotaoVoltar = (float)posYUltimoElemento + 30.0f;

    //GuiSetStyle(DEFAULT, TEXT_SIZE, 16);
    //if (GuiButton((Rectangle){posXBotaoVoltar, posYBotaoVoltar, larguraBotaoVoltar, alturaBotaoVoltar}, "Voltar")) {
        // Altere "TelaMeusPedidos" para o nome exato do enum da tela anterior no seu projeto
       // *telaAtual = TelaMeusPedidos; 
    }
}
