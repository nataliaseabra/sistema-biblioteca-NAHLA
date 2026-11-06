#include "TelaProfessor.hpp"
#include "raygui.h"
#include "raylib.h"


void TelaProfessor::drawTelaProfessor(Telas* telaAtual){


     Rectangle meuPerfil {ajustarx(300) + 305, 300, 35,35}; // mudar x e y; parametros depois
     if(GuiButton(meuPerfil, "Meu Perfil")) {
          *telaAtual = TelaMeuPerfil;
     }

     Rectangle meusEmprestimos {ajustarx(300) + 600, 300, 35,35}; // mudar x e y; parametros depois
     if(GuiButton(meusEmprestimos, "Meus Emprestimos")) {
          *telaAtual = TelaMeusEmprestimos;
     }

     Rectangle meusPedidos {ajustarx(300) + 600, 300, 35,35}; // mudar x e y; parametros depois
     if(GuiButton(meusPedidos, "Meus Pedidos")) {
          *telaAtual = TelaMeusPedidos;
     }

     Rectangle solicitarCompra {ajustarx(300) + 600, 300, 35,35}; // mudar x e y; parametros depois
     if(GuiButton(solicitarCompra, "Solicitar compra de livros")) {
     }
}