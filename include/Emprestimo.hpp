#ifndef EMPRESTIMO_H
#define EMPRESTIMO_H
/**
 * @file Emprestimo.hpp
 * @brief No arquivo Empréstimo.hpp idealizamos a Classe Empréstimo e os 
 * métodos relacionados ao ato de pegar livros em bibliotecas. A Classe Emprestimo herda de Usuario e Livro.
 */
#include <chrono>
#include "Usuario.hpp"
#include "Livro.hpp"

/**
 * @class Empréstimo
 * @brief Classe que estabelece as formas de um usuario pegar/devolver/renovar livros emprestados.
 */
class Emprestimo{
    private:
    /**
     * @struct Data_Devolucao
     * @brief Struct que armazena a data de devolução gerada após o pedido de empréstimo/renovação;
     * @param dia Dia relativo à data de devolução do empréstimo.
     * @param mes Mes relativo à data de devolução do empréstimo.
     * @param ano Ano relativo à data de devolução do empréstimo.
     */
    struct Data_Devolucao{
        int dia; 
        int mes; 
        int ano; 
        Data_Devolucao(int dia, int mes, int ano);
    };


    public:
    /**
     * @brief Checa se o aluno está com penalizações atuais que possam impedir o empréstimo. 
     * @param usuario O usuário que entrou com o pedido de empréstimo/renovação.
     * @param livro O livro que a ser emprestado.
     * @return A permissão ou a proibição do ato, a depender das penalizações do usuário.
     */
    bool permitir_emprestimo(Usuario& usuario, Livro& livro);

    /**
     * @brief Realiza o processo de empréstimo de um livro.
     * @param usuario O usuário que entrou com o pedido de empréstimo.
     * @param livro O livro que a ser emprestado.
     */
    void pegar_livro_emprestado(Usuario& usuario, Livro& livro);

    /**
     * @brief Realiza o processo de renovação do empréstimo de um livro.
     * @param usuario O usuário que entrou com o pedido de renovação.
     * @param livro O livro que a ser renovado.
     */
    void renovar_emprestimo(Usuario& usuario, Livro& livro);

    /**
     * @brief Permite a um aluno reservar um livro que não está em estoque.
     * @param usuario O usuario que desejar reservar o livro.
     * @param livro O livro a ser reservado.
     */
    void reservar_livro(Usuario& usuario, Livro& livro);

    /**
     * @brief Checa se o livro está reservado previamente.
     * @param livro O livro cujo estado de reserva deve ser checado.
     * @return O estado do livro, se está reservado ou não.
     */
    bool checar_reserva_livro(Livro& livro);

    /**
     * @brief Checa se o livro está em estoque.
     * @param livro O livro cujo estoque é checado.
     * @return O estado do livro, se está em estoque ou não.
     */
    bool checar_estoque_livro(Livro& livro);///< Checa se o livro está em estoque.

    /**
     * @brief Registra a devolução do livro pelo aluno, mudando a quantidade de exemplares no estoque, e retirando-o da posse do aluno.
     * @param usuario Usuario que efetuou a devolução.
     * @param livro O livro que está sendo devolvido.
     */
    void devolver_emprestimo(Usuario& usuario, Livro& livro);

    /**
     * @brief Calcula a data de devolução do exemplar a partir do dia em que foi efetuada uma renovação ou empréstimo.
     * @param usuario O usuario efetuando a renovação ou o empréstimo.
     * @param livro O livro que está sendo emprestado.
     */
    void calcular_data_devolucao(Usuario& usuario, Livro& livro);

    /**
     * @brief Retorna o status do empréstimo de um livro em posse de algum aluno.
     * @param usuario O usuario que está com o livro.
     * @param livro O livro que está emprestado.
     * */
    void status_emprestimo(Usuario& usuario, Livro& livro);

    /**
     * @brief Penaliza o aluno caso ele tenha devolvido o livro após a data de devolução. 
     * @param usuario O usuario com atraso na devolução
     */
    void criar_penalizacao(Usuario& usuario);   
};

#endif