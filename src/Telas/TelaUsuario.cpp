#include "../../include/Telas/TelaUsuario.hpp"
#include "raygui.h"
#include "raylib.h"
#include "TelaLogin.hpp"
bool TelaUsuario::exibir = true;
void TelaUsuario::drawTelaUsuario(Telas* telaAtual, Acervo_Livro& acervoLivro, Acervo_Pessoas& acervoPessoas){
    // if(GuiButton(Rectangle()))
   
    

     DrawText("BEM VINDO A TELA USUARIO",ajustarx(MeasureText("BEM VINDO A TELA USUARIO",16)), 200, 16, RED);
    
    if(exibir){
    acervoLivro.ExibirListaAcervo();
    exibir = false;
    }
}

