#ifndef TELAGERENCIAREMPRESTIMOS_HPP
#define TELAGERENCIAREMPRESTIMOS_HPP

#include "FuncoesUteis.hpp"
#include "Bibliotecario.hpp"

class TelaGerenciarEmprestimos{
    private:
    static int aba_atual;
    static std::string aviso_texto;
    static bool aviso_erro;
    static double aviso_tempo;
    static int id_devolucao;
    static int estado_selecionado;
    static bool conferindo_estado;

    static const int coluna_usuario;
    static const int coluna_livro;
    static const int coluna_data;
    static const int coluna_botao;
    static const int linha_lista;
    static const int linha_distancia;
    public:
    static void drawTelaGerenciarEmprestimos(Telas* telaAtual, Bibliotecario* bibliotecario_logado);
    static void drawTelaDevolucoesPendentes(const std::vector<Emprestimo>& devolucoes_pendentes);
    static void drawTelaBuscarUsuario();
    static void drawTelaConferencia(Bibliotecario* bibliotecario, const std::vector<Emprestimo>& devolucoes_pendentes);
    static void confirmar_devolucao(Bibliotecario* bibliotecario, int id_emprestimo, const std::string& estado_livro);
    static void mostrar_aviso(const std::string& texto, bool erro);

};

#endif