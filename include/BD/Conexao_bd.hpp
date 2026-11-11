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
        /**
         * @brief Insere um livro na tabela apropriada
         * @param livro livro que deseja inserir
         */
        static void inserirlivro(const Livro &livro);

        /**
         * @brief remove um livro na tabela apropriada
         * @param livro livro que deseja remover
         */
        static void removerlivro(Livro &livro);

        /**
         * @brief Insere um usuario na tabela apropriada
         * @param usuario Usuario que deseja inserir
         */
        static void inserirUsuario(const Usuario &usuario);

        //static void removerUsuario(Usuario &Usuario);
        //Definimos em uma reunião que Usuario não seria removido, só teria a conta desativada

        static void InserirEmprestimo(const Emprestimo& emprestimo);

        static void inserirPedido(const SolicitacaoCompra& pedido);

        static void atualizarLivro(const Livro& livro);

        static void atualizarUsuario(const Usuario& usuario);

        static void atualizarEmprestimo(const Emprestimo& emprestimo);
        
        static void atualizarPedido(const SolicitacaoCompra& pedido);

        static void carregarUsuarios(Acervo_Pessoas& acervoPessoas);

        static void carregarLivros();

        static std::unique_ptr<Usuario> verificarUsuarioUFMG(const std::string login);

        static std::unique_ptr<Usuario> verificarUsuarioNAHLA(const std::string login);
        /**
         * @brief Alimenta as listas dos Acervos e o que for necessário com o banco de dados
         */
        static void alimentarListas();  //Esse código tem que ser rodado no inicio do main.cpp;
                                        //Ainda não o implementei

        static void inicializarBanco();

        static Livro lerLivro(sqlite3_stmt* stmt);

        static void carregarListaEspera();

        static void adicionarListaEspera(const std::string& ISBN, const std::string& login);

        static void removerListaEspera(const std::string& ISBN, const std::string& login);

        static void carregarEmprestimos(); // não implementado ainda

        static void carregarPedidos(); // não implementado

        static void carregarReservas(); // não implementado

};
#endif