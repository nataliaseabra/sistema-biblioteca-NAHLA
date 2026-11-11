#include "../../include/Telas/TelaLogin.hpp"

#include "raygui.h"
#include "raylib.h"
#include "FuncoesUteis.hpp"
#include "Conexao_bd.hpp"
#include "Acervo_Pessoas.hpp"
#include <cctype>
#include <cstring>
#include <utility>
std::unique_ptr<Usuario> TelaLogin::usuariologado = nullptr;
char TelaLogin::login[13] = "";
char TelaLogin::senha[30] = "";
bool TelaLogin::mostrarsenha = false;
bool TelaLogin::editandoMatricula = false;
bool TelaLogin::editandoSenha = false;
char TelaLogin::senhacensurada[30] = "";
bool TelaLogin::MensagemUsuarioInexistente = false;
bool TelaLogin::MensagemContaDesativada = false;
bool TelaLogin::MensagemSenhaIncorreta = false;
double TelaLogin::tempoInicial = 0.0;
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

    DrawText("Login:",(ajustarx(300) - MeasureText("Login:",20)) - 20, 260, 20, BLACK);

    if(GuiTextBox(
            (Rectangle){ajustarx(300), 250,300,35},
            login,
            sizeof(login),
            editandoMatricula
        )){
        editandoMatricula = true;
        editandoSenha = false;
        }
    DrawText("Senha:",(ajustarx(300) - MeasureText("Login:",20)) - 20, 310, 20, BLACK);

     Rectangle campoSenha = {
      ajustarx(300),
        300,
        300,
        35
        };
    
      if (GuiTextBox(
        campoSenha,
        senha, sizeof(senha), editandoSenha))
    {
        
        editandoSenha = true;
        editandoMatricula = false;
    }

    

    Rectangle viewbutton {ajustarx(300) + 305, 300, 35,35};
    if(GuiButton(viewbutton, mostrarsenha? GuiIconText(ICON_EYE_ON, ""): GuiIconText(ICON_EYE_OFF, ""))){
        mostrarsenha = !mostrarsenha;
    }
    if(senha[0] != '\0' && !mostrarsenha){
            
            DrawRectangle(campoSenha.x + 1, campoSenha.y + 1,campoSenha.width -2, campoSenha.height -2, (Color){151, 232, 255, 255});
            for(int i=0; senha[i] != '\0';i++){
                senhacensurada[i] = '*';
            }
            DrawText(senhacensurada,campoSenha.x + 10, campoSenha.y + 10,15, BLACK);
    }
    senhacensurada[strlen(senha)] = '\0';
     bool valida = TelaLogin::ValidarMatricula();
    
        //Logica para travar botão{
         if (!valida && login[0] != '\0')
            DrawText("Digite uma matricula valida!",ajustarx(MeasureText("Digite uma matricula valida!",16)), 225, 16, RED);

        if (!valida  || senha[0]== '\0') 
            GuiSetState(STATE_DISABLED);
        bool cliquei = GuiButton((Rectangle){ajustarx(300), 350, 300,50}, "Entrar");
        if(cliquei){
            MensagemUsuarioInexistente = false;
            MensagemContaDesativada = false;
            MensagemSenhaIncorreta = false;
            std::string loginString(login); 
            std::unique_ptr<Usuario> auxUsuario = Conexao_bd::verificarUsuarioNAHLA(loginString);
            if(auxUsuario == nullptr){
                MensagemUsuarioInexistente = true;
                tempoInicial = GetTime();
            }else{
                std::string senhaString(senha);
                    if(auxUsuario->get_senha() == senhaString){
                        if(auxUsuario->is_ativo()){
                            Acervo_Pessoas acervoaux(*auxUsuario);
                            usuariologado = std::move(auxUsuario);
                            secaoAtual = Inicio;
                            opcaoMenu = 0;
                            if(usuariologado->get_id() == 10 || usuariologado->get_id() == 11 || usuariologado->get_id() == 14)
                                 
                                *telaAtual = TelaMeusPedidos;
                                //*telaAtual = TelaUsuario;
                            else if(usuariologado->get_id() == 12)
                                *telaAtual = TelaProfessor;
                            else if(usuariologado->get_id() == 13)
                                *telaAtual = TelaBibliotecario;
                        }else{
                            MensagemContaDesativada = true;
                            tempoInicial = GetTime();    
                        }
                    }else{
                        MensagemSenhaIncorreta = true;
                        tempoInicial = GetTime();
                    }
                }   
        }
        if (MensagemUsuarioInexistente) {
            if (GetTime() - tempoInicial >= 3.0) {
                MensagemUsuarioInexistente = false;
            }

            if (MensagemUsuarioInexistente) {
                DrawText("Usuário Inexistente",ajustarx(MeasureText("Usuário Inexistente",16)), 200, 16, RED);
            }
        }

        if (MensagemContaDesativada) {
            if (GetTime() - tempoInicial >= 3.0) {
                MensagemContaDesativada = false;
            }

            if (MensagemContaDesativada) {
                DrawText("Conta desativada. Trate a questão presencialmente!",ajustarx(MeasureText("Conta desativada. Trate a questão presencialmente!",16)), 200, 16, RED);
            }
        }

        if (MensagemSenhaIncorreta) {
            if (GetTime() - tempoInicial >= 3.0) {
                MensagemSenhaIncorreta = false;
            }

            if (MensagemSenhaIncorreta) {
                DrawText("Senha Incorreta",ajustarx(MeasureText("Senha Incorreta",16)), 200, 16, RED);
            }
        }
            
        GuiSetState(STATE_NORMAL);
        //}
}

const std::unique_ptr<Usuario>& TelaLogin::getUsuarioLogado(){
    return TelaLogin::usuariologado;
}
const char* TelaLogin::getLogin() const
{
    return login;
}

const char* TelaLogin::getSenha() const
{
    return senha;
}