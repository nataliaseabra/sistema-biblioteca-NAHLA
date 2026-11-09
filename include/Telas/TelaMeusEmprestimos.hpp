#ifndef TELAMEUSEMPRESTIMOS_HPP
#define TELAMEUSEMPRESTIMOS_HPP

#include "FuncoesUteis.hpp"
#include "Usuario.hpp"

class TelaMeusEmprestimos{
    private:
    static bool confirmando_renovacao;
    static int id_renovacao_pendente;
    static std::string aviso_texto;
    static bool aviso_erro;
    static double aviso_tempo;
    static bool confirmando_devolucao;
    static int id_devolucao_pendente;

    public:
    static void drawTelaMeusEmprestimos(Telas* telaAtual, Usuario* usuario_logado);
    static void mostrar_aviso(const std::string& texto, bool erro);
    static void renovar(int id_emprestimo);

};
#endif