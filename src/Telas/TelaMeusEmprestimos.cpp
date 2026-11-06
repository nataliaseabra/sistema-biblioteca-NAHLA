#include "TelaMeusEmprestimos.hpp"
#include "raygui.h"
#include "raylib.h"
void TelaMeusEmprestimos::drawTelaMeusEmprestimos(Telas* telaAtual, Usuario* usuario_logado){
    try {ClearBackground(RAYWHITE);

    DrawText(
        "MEUS EMPRESTIMOS",
        ajustarx(MeasureText("MEUS EMPRESTIMOS", 30)),
        70, 30, DARKBLUE
    );

    DrawText(
        "Meus emprestimos ativos",
        100, 180, 22, DARKBLUE //posição horizontal, vertical, tamanho, cor
    );

    if(GuiButton(
        Rectangle{100, 255, 250, 40},
        "Renovar empréstimos"
    ));

    DrawText(
        "Minhas reservas",
        100, 325, 22, DARKBLUE
    );

    DrawText(
        "Historico de emprestimos",
        100, 415, 22, DARKBLUE
    );
    
    const auto& historico = usuario_logado->get_historico_emprestimos();

    int y = 420;

    for (const Emprestimo& emprestimo : historico) {
        DrawText(
            TextFormat("Emprestimo #%d", emprestimo.id_emprestimo),
            50, y, 18, DARKBLUE
        );

        DrawText(
            emprestimo.livro->get_titulo().c_str(),
            250, y, 18, BLACK
        );

        y += 35;
    }
    }catch (...){
        
    };
}