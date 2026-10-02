/**
 * @file Usuario.hpp
 * @brief Define o TAD Usuario
 */
#ifndef USUARIO_H
#define USUARIO_H

#include "Livro.hpp"
#include "Acervo_Livro.hpp"

#include <iostream>

/**
 * @class Usuario
 * @brief Representa um usuário do sistema.
 */
class Usuario {
    private:
        struct Node_Livros_usuario{
            Livro::Livro* livro;
            NodeLivros_usuario* next;
        };
        struct ListaDeLivros_usuario{
            NodeLivros_usuario* head = nullptr;
            NodeLivros_usuario* tail = nullptr;
        };
        ListaDeLivros_usuario lista;    ///< Lista de livros do usuário.
        int id;                         ///< Identificador do usuário.
        int login;                      ///< Forma de acesso do usuário.
        int quantidade_livros;          ///< Quantidade de livros que o usuário possui.
        std::string senha;              ///< Senha do usuário.
        std::string nome;               ///< Nome do usuário.
        bool penalizado;                ///< Indica se o usuário possui multa/foi penalizado.

    public:
        /**
         * @brief Construtor de Usuario.
         * @param id Identificador do usuário.
         * @param login Login (forma de acesso) do usuário.
         * @param senha Senha do usuário.
         * @param nome Nome do usuário.
         */
        Usuario(int id, int login, std::string senha, std::string nome);

        /**
         * @brief Modifica o estado de penalização do usuário.
         * @param penalizado Novo estado de penalização.
         * @return O novo estado de penalização.
         */
        bool set_penalizado(bool penalizado);

        /**
         * @brief Obtém o login do usuário.
         * @return Login do usuário.
         */
        int get_login();

        /**
         * @brief Obtém a quantidade de livros que o usuário possui.
         * @return Quantidade de livros do usuário.
         */
        int get_quantidade_livros();

        /**
         * @brief Verifica se o usuário está penalizado.
         * @return true se o usuário estiver penalizado, false caso contrário.
         */
        bool is_penalizado();

        /**
         * @brief Insere um livro na lista de livros do usuario.
         * @param livro o livro que vai ser adicionado
         */
        void inserir_livro(Livro::Livro* livro);

        /**
         * @brief remove um livro na lista de livros do usuario.
         * @param livro o livro que vai ser retirado
         */
        void remover_livro(Livro::Livro* livro);

        /**
         * @brief mostra os livros que o usuario possui agora
         */
        void imprimir_livros();
};

#endif
