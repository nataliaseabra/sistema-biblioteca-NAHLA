#ifndef TELA_LOGIN_HPP
#define TELA_LOGIN_HPP

#include "FuncoesUteis.hpp"

class TelaLogin{
    private:
        static char login[13];
        static char senha[30];
        static bool editandoMatricula;
        static bool editandoSenha;
        static bool mostrarsenha;
        static bool ValidarMatricula();
        static char senhacensurada[30];
        static bool MensagemUsuarioInexistente;
        static bool MensagemContaDesativada;
        static bool MensagemSenhaIncorreta;
        static double tempoInicial;

    public:
        static void drawLogin(Telas* telaAtual);
        const char* getLogin() const;
        const char* getSenha() const;
};
#endif