/**
 * @file Gerenciador_Emprestimo.hpp
 * @brief No arquivo Gerenciador_Emprestimo.hpp idealizamos a Classe Gerenciador_Empréstimo 
 * e os métodos relacionados o ato de pegar livros em bibliotecas.
 */
#ifndef GERENCIADOR_EMPRESTIMO_H
#define GERENCIADOR_EMPRESTIMO_H

#include <chrono>
#include <map>
#include <vector>
#include <string>
#include "Usuario.hpp"
#include "Livro.hpp"

class Acervo_Livro;

/**
 * @struct Emprestimo
 * @brief Struct que armazena as informações sobre um empréstimo
 */
struct Emprestimo{
    int id_emprestimo = 0;///< O ID do empréstimo (único).
    std::shared_ptr<Usuario> usuario = nullptr; ///< O usuário que realizou o empréstimo.
    Livro* livro = nullptr; ///< O livro que foi emprestado.
    std::string isbn; ///< O ISBN do livro que foi emprestado.
    std::chrono::system_clock::time_point data_Emprestimo; //< Data na qual o livro foi emprestado.
    std::chrono::system_clock::time_point data_Devolucao; //< É a data prevista para a devolução do livro.
    std::chrono::system_clock::time_point data_Devolucao_Real; ///< É a data em que a devolução do livro foi solicitada.
    bool devolucao_solicitada = false; ///< Variável que armazena se o usuário pediu para devolver (true) ou não (false) o livro.
    bool ativo = true; ///< Indica se o empréstimo está em ativo (true) ou não (false).
    bool livro_danificado = false; ///< Indica se o livro deste empréstimo foi danificado (true) ou não (false).
    bool livro_inutilizavel = false; ///< Indica que o livro esta inutilizavel.

};

/**
 * @class Gerenciador_Emprestimo
 * @brief Classe que estabelece as formas de um usuario pegar/devolver/renovar livros emprestados.
 */
class Gerenciador_Emprestimo{
    private:
    static int id_atual; ///< Armazena o ID atual de um determinado empréstimo.

    /**
     * @brief Um map que armazena o id dos empréstimos.
     * Consultamos pelo id de qual empréstimo se trata e encontramos os dados de quem o fez e qual livro foi pego,
     * alem de sua respectiva data de devolução.
     */
    static std::map<int, Emprestimo> emprestimos;

    /**
     * @brief Um map que armazena todas as reservas.
     * Consultamos pela chave, que é o login do usuario, e encontramos o vetor de ISBNs dos livros que ele reservou.
     */
    static std::map<std::string, std::vector<std::string>> reservas;

    public:
    /**
     * @brief Checa se o aluno está com penalizações atuais que possam impedir o empréstimo. 
     * @param usuario O usuário que entrou com o pedido de empréstimo/renovação.
     * @return A permissão (true) ou a proibição (false) do ato.
     */
    static bool permitir_emprestimo(std::shared_ptr<Usuario>& usuario);

    /**
     * @brief Realiza o processo de empréstimo de um livro.
     * @param usuario O usuário que entrou com o pedido de empréstimo.
     * @param livro O livro que a ser emprestado.
     * @param acervo O objeto de acervo para que sejam realizadas nele as devidas alterações de estoque.
     * @return Retorna o ID do empréstimo realizado ( > 0), ou retorna (0) se o livro não está disponível 
     * e o usuário entrou pra lista de espera ou retorna (-1) caso não tenha sido possível realizar o empréstimo 
     * nem entrar na lista de espera.
     */
    static int pegar_livro_emprestado(std::shared_ptr<Usuario>& usuario, Livro& livro, Acervo_Livro& acervo);

    /**
     * @brief Insere empréstimos no mapa global de empréstimos.
     * @param emprestimo O empréstimo a ser adicionado na mapa global.
     */
    static void adicionar_emprestimos(Emprestimo& emprestimo);

    /**
     * @brief Realiza a busca de empréstimo por meio de seu id.
     * @param id O id em questão cujo empréstimo deseja-se encontrar.
     * @return Um ponteiro do empréstimo encontrado (se não encontrá-lo retorna-se nullptr).
     */
    static Emprestimo* buscar_emprestimo(int id);

    /**
     * @brief Realiza o processo de renovação de um empréstimo.
     * @param emprestimo O empréstimo que está sendo renovado.
     * @param acervo O objeto de acervo para que sejam realizadas nele as devidas alterações de estoque.
     * @return Retorna o ID do novo empréstimo realizado ( > 0), ou retorna (0) se o livro não está disponível
     *  e o usuário entrou pra lista de espera ou retorna (-1) caso não tenha sido possível realizar o empréstimo, 
     * seja por usuario estar penalizado ou pelo emprestimo estar atrasado.
     */
    static int renovar_emprestimo(Emprestimo& emprestimo, Acervo_Livro& acervo);

    /**
     * @brief Permite a um aluno reservar um livro que não está em estoque.
     * @param usuario O usuario que desejar reservar o livro.
     * @param livro O livro a ser reservado.
     */
    static void entrar_lista_espera(std::shared_ptr<Usuario>& usuario, Livro& livro);

    /**
     * @brief Insere uma reserva feita por um usuário no mapa global de reservas.
     * @param usuario O usuário que fez a reserva.
     * @param livro O livro cuja lista de espera o usuário foi inserido em.
     */
    static void adicionar_reservas(std::shared_ptr<Usuario>& usuario, const Livro& livro);

    /**
     * @brief Permite a um usuário sair da lista de espera de um livro que não está em estoque.
     * @param usuario O usuario que desejar sair da lista de livro.
     * @param livro O livro a ser reservado.
     */
    static void sair_lista_espera(std::shared_ptr<Usuario>& usuario, Livro& livro);

    /**
     * @brief Checa se o livro está reservado previamente.
     * @param livro O livro cujo estado de reserva deve ser checado.
     * @return O estado da lista de espera, se está livre (true) ou não (false).
     */
    static bool lista_espera_livro_livre(Livro& livro);

    /**
     * @brief Checa se o livro está em estoque.
     * @param acervo O objeto de acervo da biblioteca.
     * @param ISBN O ISBN do livro cujo estoque é checado.
     * @return O estado do livro, se está em estoque (true) ou não (false).
     */
    static bool estoque_contem_livro(Acervo_Livro& acervo, const std::string ISBN);

    /**
     * @brief Registra a devolução do livro pelo aluno, mudando a quantidade de exemplares no estoque, e retirando-o da posse do aluno.
     * @param emprestimo O empréstimo que está sendo finalizado.
     * @param acervo O objeto de acervo para que sejam realizadas nele as devidas alterações de estoque.
     * @return O status da devolução: se foi finalizada (true), se não (false).
     */
    static bool devolver_emprestimo(Emprestimo& emprestimo, Acervo_Livro& acervo);

    /**
     * @brief Calcula a data de devolução de um empréstimo.
     * @param emprestimo O emprestimo que acaba de ser realizado.
     */
    static void calcular_data_devolucao(Emprestimo& emprestimo);

    /**
     * @brief Função que gera a data de hoje (data na qual está sendo realizada a devolução de um empréstimo).
     * @param emprestimo O empréstimo que está sendo devolvido.
     */
    static void gerar_data_hoje(Emprestimo& emprestimo);

    /**
     * @brief Checa se o empréstimo de um livro em posse de algum aluno está atrasado em relação ao prazo correto.
     * @param emprestimo Recebe o empréstimo em questão
     * @return Se está atrasado (true) ou não (false)
     * */
    static bool checar_atraso(const Emprestimo& emprestimo);

    /**
     * @brief Retorna o status de um empréstimo.
     * @param emprestimo O empréstimo cujo status está sendo checado.
     * @return Se o empréstimo está ativo (true) ou não (false).
     * */
    static bool status_emprestimo(Emprestimo& emprestimo);

    /**
     * @brief Penaliza o aluno caso ele tenha devolvido o livro após a data de devolução, ou danificado um exemplar. 
     * @param usuario O usuario com atraso na devolução.
     * @param emprestimo Usa o empréstimo para certificar de que (em caso de atraso) o usuário permaneça sem poder 
     * realizar empréstimos por um intervalo tempo igual ao intervalo de tempo do atraso. 
     */
    static void criar_penalizacao(Usuario& usuario, Emprestimo& emprestimo);

    /**
     * @brief Penalizar o usuário quando o livro foi danificado durante o empréstimo
     * @param usuario Usuário que danificou o livro
     * @param emprestimo Empréstimo em que o livro foi danificado
     * @param estado_livro Estado do livro após ocorrido o dano no empréstimo
     */
    static void penalizar_livro_danificado(Usuario& usuario, Emprestimo& emprestimo, std::string estado_livro);

    /**
     * @brief Função que garante o andamento da lista de espera do livro,
     *  e que chama o próximo usuário da lista para realizar seu empréstimo.
     * @param emprestimo O empréstimo anterior ao que possivelmente vai ser criado.
     * @param acervo O objeto de acervo para que sejam realizadas nele as devidas alterações de estoque.
     * @return Retorna o ID do novo empréstimo caso ele seja realizado (> 0) e 
     * retorna -1 caso não haja empréstimos a serem feitos para esse determinado livro.
     */
    static int chamar_proximo_emprestimo(Emprestimo& emprestimo, Acervo_Livro& acervo);

    /**
    * @brief Função que auxilia na implementação das telas na obtenção dos empréstimos 
    * com os dados mais atualizados de cada usuário.
    * @param login Login do usuário que está usando o sistema.
    * @return As cópias dos empréstimos atualizados desse usuário.
    */
    static std::vector<Emprestimo> emprestimos_totais_usuario(const std::string& login);

    /**
     * @brief Função que auxilia na implementação das telas, por meio da obtenção 
     * das reservas de um determinado usuário.
     * @param login Login do usuário que está usando o sistema.
     * @return Um vetor com as cópias atualizadas dos ISBNs dos livros reservados pelo usuário.
     */
    static std::vector<std::string> reservas_do_usuario(const std::string& login);

    /**
     * @brief Função utilizada pelo usuário pede para devolver um empréstimo. O pedido fica pendente até o bibliotecário conferir.
     * @param id_emprestimo ID do empréstimo que está sendo devolvido.
     * @return A função retorna se o pedido foi registrado (true) ou, caso o empréstimo não exista ou já tenha sido
     * devolvido (false).
     */
    static bool solicitar_devolucao(int id_emprestimo);

    /**
     * @brief Função que retorna os pedidos de devolução que ainda não foram conferidos pelo bibliotecário.
     * @return A função retorna um vetor com empréstimos ativos e com devolução solicitada.
     */
    static std::vector<Emprestimo> devolucoes_pendentes();

    /**
     * @brief Função utilizada pelo bibliotecário para recusar a devolução de um empréstimo (ex: caso o livro não tenha sido devolvido).
     * Após recusar, o pedido de devolução é cancelado e o empréstimo continua ativo.
     * @param id_emprestimo ID do empréstimo cuja devolução foi solicitada pelo usuário.
     * @return Se o pedido foi recusado (true), ou se não (false).
     */
    static bool recusar_devolucao(int id_emprestimo);

    /**
     * @brief Função que auxilia na implementação dos testes:
     * Apaga todos os empréstimos da lista de empréstimos, apaga as reservas da lista de reservas e reinicia o id para zero.
     */
    static void limpar_dados_emprestimos();

     /**
     * @brief Função que retorna a quantidade de empréstimos ativos de um usuário.
     * @param login O login do usuário cuja quantidade de empréstimos vigentes deseja-se saber.
     * @return A quantidade de empréstimos daquele usuário.
     */
    static int emprestimos_ativos_usuario(const std::string login);
};

#endif