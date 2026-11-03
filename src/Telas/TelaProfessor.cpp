#include "TelaProfessor.hpp"
#include "raygui.h"
#include "raylib.h"


void TelaProfessor::drawTelaProfessor(Telas* telaAtual){
     DrawText("BEM VINDO A TELA PROFESSOR",ajustarx(MeasureText("BEM VINDO A TELA PROFESSOR",16)), 200, 16, RED);
}
