#ifndef TELA_LOGIN_HPP
#define TELA_LOGIN_HPP


class TelaLogin{
    private:
        static char login[13] ="";
        static char senha[30] = "";
        static bool editandoMatricula = false;
        static bool editandoSenha = false;

        static bool ValidarMatricula();

    public:
        static void drawLogin(Telas* telaAtual);
        const char* getLogin() const;
        const char* getSenha() const;
};
#endif