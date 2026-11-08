#include "TelaBibliotecario.hpp"
#include "raygui.h"
#include "raylib.h"
#include "Acervo_Livro.hpp"
#include "Livro.hpp"
#include "Validador.hpp"
#include "TelaUsuario.hpp"
std::string TelaBibliotecario::mensagem_erro = "";
bool TelaBibliotecario::exibir_mensagem_erro = false;



void TelaBibliotecario::desenharConteudoBibliotecario(Telas* telaAtual, Bibliotecario* bibliotecario_logado, Acervo_Livro& acervoLivro, Acervo_Pessoas& acervoPessoas){

}


void TelaBibliotecario::drawTelaBibliotecario(Telas* telaAtual, Bibliotecario* bibliotecario_logado, Acervo_Livro& acervoLivro, Acervo_Pessoas& acervoPessoas){
     // desenharConteudoBibliotecario();
     desenharMenuBibliotecario();
    
     // DrawText("BEM VINDO A TELA BIBLIOTECARIO",ajustarx(MeasureText("BEM VINDO A TELA BIBLIOTECARIO",16)), 200, 16, RED);

     // int id_pedido = 1;
     // Acervo_Livro acervo;
     // Livro livro("titulox", "autorx", "paisx", "ediorax", 2025, "1243232", "324223222222", 9);
     // try {
     //      bibliotecario_logado->catalogar_livro(id_pedido, acervo, livro);
     //      mensagem_erro = "Livro catalogado com sucesso!";
     // } catch (const std::exception& e) {
     //      mensagem_erro = e.what();
     // }
}
