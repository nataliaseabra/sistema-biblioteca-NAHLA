#ifndef TELAPROFESSORHPP
#define TELAPROFESSORHPP

#include "TelaProfessor.hpp"
#include "raygui.h"
#include "raylib.h"
#include "TelaUsuario.hpp"
#include "Acervo_Livro.hpp"

class TelaProfessor{
    public:
    static void desenharConteudoProfessor(Telas* telaAtual, Acervo_Livro acervoLivro);
    static void drawTelaProfessor(Telas *telaAtual, Acervo_Livro& acervoLivro);

};

#endif
