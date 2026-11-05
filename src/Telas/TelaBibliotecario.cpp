#include "TelaBibliotecario.hpp"
#include "raygui.h"
#include "raylib.h"
void TelaBibliotecario::drawTelaBibliotecario(Telas* telaAtual){
     DrawText("BEM VINDO A TELA BIBLIOTECARIO",ajustarx(MeasureText("BEM VINDO A TELA BIBLIOTECARIO",16)), 200, 16, RED);
}
