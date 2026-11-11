/**
 * @file Usuario.hpp
 * @brief Define o TAD Usuario
 */
#ifndef USUARIO_H
#define USUARIO_H

#include "Livro.hpp"
#include "Acervo_Livro.hpp"
#include "Gerenciador_Emprestimo.hpp"

#include <list>
#include <algorithm>
#include <chrono>
#include <iostream>
#include <memory>


using Data = std::chrono::system_clock::time_point;

struct Emprestimo; //forward declaration
/**
 * @class Usuario
 * @brief Representa um usuário do sistema.
 */
class Usuario {
    private:
        std::list<Emprestimo> Historico_emprestimos; ///< Historico de emprestimos de usuário, id como chave
        Data Data_penalização_fim;///<Data do fim da penalização
        std::list<Livro> Livros_em_espera;///< Lista de livros que o usuario esta em espera.
        int id;///< Identificador do usuário.
        std::string login;///< Forma de acesso do usuário.
        std::string senha;///< Senha do usuário.
        std::string nome;///< Nome do usuário.
        bool penalizado = false;///< Indica se o usuário possui multa/foi penalizado, começa em false pois um usuario não pode ser instanciado já com uma penalização.
        bool conta_ativa = true;///< Indica se a conta está ou não ativa, se o usuario foi instanciado então tem que estar ativa em principio.
        
    public:
        /**
         * @brief Construtor de Usuario.
         * @param id Identificador do usuário.
         * @param login Login (forma de acesso) do usuário.
         * @param senha Senha do usuário.
         * @param nome Nome do usuário.
         */
        Usuario(int id, std::string login, std::string senha, std::string nome);

        /**
         * @brief Modifica o estado de penalização do usuário.
         * @param penalizado Novo estado de penalização.
         */
        void set_penalizado(bool penalizado);

        /**
         * @brief Obtém o login do usuário.
         * @return Login do usuário.
         */
        std::string get_login() const;

         /**
         * @brief Obtém o id de usuário
         * @return id do usuario.
         */

        int get_id() const;

        /**
         * @brief muda a senha do usuário.
         * @param senha nova senha do usuário
         */

        void set_senha(std::string senha);

        /**
         * @brief retorna a senha do usuário.
         * @return senha do usuário
         */

        std::string get_senha() const;

        /**
         * @brief Retorna o nome do usuário.
         * @return nome do usuário.
         */
        std::string get_nome() const;
        /**
         * @brief Obtém a a lista de livros do usuário.
         * @return lista de livros do usuario.
         */
        const std::list<Livro>& get_Lista_Livros_Usuario() const;

        /**
         * @brief Verifica se o usuário está penalizado.
         * @return true se o usuário estiver penalizado, false caso contrário.
         */
        bool is_penalizado() const;

        /**
         * @brief Insere um livro na lista de livros do usuario.
         * @param livro o livro que vai ser adicionado
         */
        void inserir_livro(const Livro& livro);

        /**
         * @brief remove um livro na lista de livros do usuário através do seu ISBN.
         * @param livro o livro que vai ser retirado
         */
        void remover_livro(const std::string ISBN);

        /**
         * @brief Verifica se a conta do usuário está ativa.
         * @return true se a conta está ativa, false caso contrário.
         */
        bool is_ativo() const;

        /**
         * @brief Muda o status ativo da conta.
         * @param ativo é o novo status
         */
        void set_conta_ativa(bool ativo);

        /**
         * @brief função  para definir o limite dias que o usuário pode possuir.
         * @return o limite de dias em inteiros.
         */
        int get_limite_dias() const;

        /**
         * @brief função para definir o limite de livros que o usuário pode possuir.
         * @return o limite de obras em inteiros.
         */
        int get_limite_obras() const;

        /**
         * @brief Destrutor virtual da classe usuario
         */
        virtual ~Usuario();

        /**
         * @brief Obtém a data de fim da penalização do Usuário.
         * @return a data da penalização.
         */
        Data get_data_penalizacao_fim() const;

        /**
         * @brief setar a data do fim da penalização do Usuario.
         * @param data é a nova data
         */
        void set_data_penalizacao_fim(Data &data);

        /**
         * @brief Insere um emprestimo no historico do Usuario.
         * @param emprestimo é o emprestimo a ser inserido.
         */
        void inserir_historico_emprestimo(Emprestimo &emprestimo);

        /**
         * @brief Obtém o historico de emprestimos de Usuário.
         * @return o histórico de emprestimo.
         */
        std::list<Emprestimo> get_historico_emprestimos();

};

#endif