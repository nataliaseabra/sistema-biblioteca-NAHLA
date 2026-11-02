#include "../../include/Telas/TelaLogin.hpp"

#include "raygui.h"
#include "raylib.h"

#include <cctype>

#include "../../include/Telas/FuncoesUteis.hpp"
bool TelaLogin::ValidarMatricula(){
    if (login[0] == '\0')
        return false;

    for (int i = 0; login[i] != '\0'; i++)
        {
            if (!std::isdigit(
                    static_cast<unsigned char>(login[i])))
            {
                return false;
            }
        }
    return true;  
}

void TelaLogin::drawLogin(Telas* telaAtual){
    DrawText(
            "NAHLA - LOGIN",
            ajustarx(MeasureText("NAHLA - LOGIN", 30)), //Calcula o espaçamento do texto 
            100, 30, DARKBLUE
            );
    
    DrawText(
        "SISTEMA DE BIBLIOTECA",
        ajustarx(MeasureText("SISTEMA DE BIBLIOTECA", 18)),
        145, 18, GRAY
    );

    DrawText("Login:",ajustarx(MeasureText("Login",70)), 242, 20, BLACK);

    if(GuiTextBox(
            (Rectangle){ajustarx(300), 235,300,35},
            login,
            sizeof(login),
            editandoMatricula
        )){
        editandoMatricula = true;
        editandoSenha = false;
        }
    DrawText("Senha:",ajustarx(MeasureText("Senha",70)), 302, 20, BLACK);

      if (GuiTextBox(
        (Rectangle){ajustarx(300), 295, 300, 35},
        senha, sizeof(senha), editandoSenha))
    {
        editandoSenha = true;
        editandoMatricula = false;
    }
     bool valida = TelaLogin::ValidarMatricula();
        //Logica para travar botão{
         if (!valida && login[0] != '\0')
            DrawText("Digite uma matricula valida!",ajustarx(MeasureText("Digite uma matricula valida!",70)), 340, 16, RED);

        if (!valida) 
            GuiSetState(STATE_DISABLED);
            bool cliquei = GuiButton((Rectangle){ajustarx(300), 370, 300,45}, "Entrar");
            if(cliquei)
            {
             DrawText("cliquei",ajustarx(MeasureText("cliquei",100)), 250, 20, DARKGREEN);
            }
            
        GuiSetState(STATE_NORMAL);
        //}
}

const char* TelaLogin::getLogin() const
{
    return login;
}

const char* TelaLogin::getSenha() const
{
    return senha;
}