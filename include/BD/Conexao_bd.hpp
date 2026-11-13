/**
 * @file Conexao_bd.hpp.
 * @brief Responsável pelo BD.
 */
#ifndef CONEXAO_BD_HPP
#define CONEXAO_BD_HPP

#include "Banco_de_dados.hpp"
#include "Livro.hpp"
#include "Usuario.hpp"
#include "Acervo_Livro.hpp"
#include <iostream>
#include "Acervo_Pessoas.hpp"
using Data = std::chrono::system_clock::time_point;

class Conexao_bd{
    private:
        static Banco_de_dados NAHLAbd; ///< Representa o banco de dados, todas as informações serão contidas

    public:

        static void usarBancoPadrao();

        static void usarBancoTeste();

        /**
         * @brief Insere um livro na tabela SQL apropriada
         * @param livro livro que deseja inserir
         */
        static void inserirlivro(const Livro &livro);

        /**
         * @brief remove um livro na tabela SQL apropriada
         * @param livro livro que deseja remover
         */
        static void removerlivro(Livro &livro);

        /**
         * @brief Insere um usuario na tabela SQL apropriada
         * @param usuario Usuario que deseja inserir
         */
        static void inserirUsuario(const Usuario &usuario);

        //static void removerUsuario(Usuario &Usuario);
        //Definimos em uma reunião que Usuario não seria removido, só teria a conta desativada
        /**
         * @brief Insere um emprestimo na tabela SQL apropriada
         * @param emprestimo emprestimo que deseja inserir
         */
        static void InserirEmprestimo(const Emprestimo& emprestimo);

        /**
         * @brief Insere um pedido na tabela SQL apropriada
         * @param pedido pedido que deseja inserir
         */
        static void inserirPedido(const SolicitacaoCompra& pedido);

        /**
         * @brief Atualiza os dados de um livro na tabela SQL apropriada
         * @param livro livro que deseja atualizar
         */
        static void atualizarLivro(const Livro& livro);

        /**
         * @brief Atualiza os dados de um usuario na tabela SQL apropriada
         * @param usuario usuario que deseja atualizar
         */
        static void atualizarUsuario(const Usuario& usuario);

        /**
         * @brief Atualiza os dados de um emprestimo na tabela SQL apropriada
         * @param emprestimo emprestimo que deseja atualizar
         */
        static void atualizarEmprestimo(const Emprestimo& emprestimo);
        
        /**
         * @brief Atualiza os dados de um pedido na tabela SQL apropriada
         * @param pedido pedido que deseja atualizar
         */
        static void atualizarPedido(const SolicitacaoCompra& pedido);

        /**
         * @brief Responsável por carregar as list/maps etc. que contém usuario
         */
        static void carregarUsuarios();

        /**
         * @brief Responsável por carregar as list/maps etc. que contém livro
         */
        static void carregarLivros();

        /**
         * @brief Checa se o usuario existe dentro do banco de dados da UFMG
         * @param login login do usuario procurado
         * @return retorna um ponteiro para usuario
         */
        static std::shared_ptr<Usuario> verificarUsuarioUFMG(const std::string login);

        /**
         * @brief Checa se o usuario existe dentro do banco de dados da NAHLA
         * @param login login do usuario procurado
         * @return retorna um ponteiro para o usuario
         */
        static std::shared_ptr<Usuario> verificarUsuarioNAHLA(const std::string login);

        /**
         * @brief Alimenta as listas dos Acervos e o que for necessário com o banco de dados
         */
        static void alimentarListas(); 

        /**
         * @brief inicializa o banco com os dados padrões
         */
        static void inicializarBanco();

        static Livro lerLivro(sqlite3_stmt* stmt);

        /**
         * @brief Responsável por carregar as listas de espera para livros
         */
        static void carregarListaEspera();

        /**
         * @brief Adiciona um usuario a lista de espera de um livro
         * @param ISBN ISBN do livro
         * @param login login do usuario
         */
        static void adicionarListaEspera(const std::string& ISBN, const std::string& login);

        /**
         * @brief Remove um usuario da lista de espera de um livro
         * @param ISBN ISBN do livro
         * @param login login do usuario
         */
        static void removerListaEspera(const std::string& ISBN, const std::string& login);

        /**
         * @brief Responsável por carregar todos os emprestimos do banco de dados para o sistema
         */
        static void carregarEmprestimos(); 

        /**
         * @brief Responsável por carregar todos os pedidos do banco de dados para o sistema
         */
        static void carregarPedidos(); 

        static void limparBancoDados();

};
#endif