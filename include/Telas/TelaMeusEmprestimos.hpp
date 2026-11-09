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
    static int aba_atual;
    
    static const int coluna_titulo;
    static const int coluna_data;  
    static const int coluna_renovar;
    static const int coluna_devolver;
    static const int linha_lista;
    static const int linha_distancia;

    public:
    static void drawTelaMeusEmprestimos(Telas* telaAtual, Usuario* usuario_logado);

    static void drawTelaEmprestimosAtivos(const std::vector<Emprestimo>& historico);
 
    static void drawTelaDevolucoes(const std::vector<Emprestimo>& historico);
 
    static void drawTelaReservas(const std::vector<std::string>& reservas);
 
    static void drawTelaHistoricoEmprestimos(const std::vector<Emprestimo>& historico);

    static void drawTelaConfirmacao();

    typedef std::chrono::system_clock::time_point Data;

    static std::string texto_data(Data data);

    static std::string get_titulo_do_livro(const std::string& ISBN, const Acervo_Livro& acervo, bool& encontrado);

    static void mostrar_aviso(const std::string& texto, bool erro);

    static void renovar(int id_emprestimo);
};
#endif