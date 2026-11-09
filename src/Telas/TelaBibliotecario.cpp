#include "TelaBibliotecario.hpp"
#include "raygui.h"
#include "raylib.h"
#include "Acervo_Livro.hpp"
// #include "Livro.hpp"
// #include "Validador.hpp"

#include "TelaProfessor.hpp"

void TelaBibliotecario::desenharConteudoBibliotecario(Telas* telaAtual, Bibliotecario* bibliotecario_logado, Acervo_Livro& acervoLivro, Acervo_Pessoas& acervoPessoas){
     TelaProfessor::desenharConteudoProfessor(telaAtual, acervoLivro);
     switch(secaoAtual){
          case SecaoTelaInicial::GerenciarEmprestimos:
               *telaAtual = TelaGerenciarEmprestimos;
               break;
          case SecaoTelaInicial::GerenciarBiblioteca:
               *telaAtual = TelaGerenciarBiblioteca;
               break;
          default:
               break;
     }
}


void TelaBibliotecario::drawTelaBibliotecario(Telas* telaAtual, Bibliotecario* bibliotecario_logado, Acervo_Livro& acervoLivro, Acervo_Pessoas& acervoPessoas){
     desenharHeader(telaAtual);
     desenharMenuBibliotecario();
     TelaBibliotecario::desenharConteudoBibliotecario(telaAtual, bibliotecario_logado, acervoLivro, acervoPessoas);
}
