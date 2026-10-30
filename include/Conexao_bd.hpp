#ifndef CONEXAO_BD_HPP
#define CONEXAO_BD_HPP

#include "Banco_de_dados.hpp"
#include "Livro.hpp"
#include "Usuario.hpp"
#include "Acervo_Livro.hpp"
#include "Acervo_Pessoas.hpp"

class Conexao_bd{
    private:
        static Banco_de_dados NAHLAbd; ///< Representa o banco de dados, todas as informações serão contidas

    public:
        /**
         * @brief Insere um livro na tabela apropriada
         * @param livro livro que deseja inserir
         */
        static void inserirlivro(Livro &livro);

        /**
         * @brief remove um livro na tabela apropriada
         * @param livro livro que deseja remover
         */
        static void removerlivro(Livro &livro);

        /**
         * @brief Insere um usuario na tabela apropriada
         * @param usuario Usuario que deseja inserir
         */
        static void inserirUsuario(Usuario &usuario);

        //static void removerUsuario(Usuario &Usuario);
        //Definimos em uma reunião que Usuario não seria removido, só teria a conta desativada

        /**
         * @brief Alimenta as listas dos Acervos e o que for necessário com o banco de dados
         */
        static void alimentarListas();  //Esse código tem que ser rodado no inicio do main.cpp;
                                        //Ainda não o implementei


};
#endif