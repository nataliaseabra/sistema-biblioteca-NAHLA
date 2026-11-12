/**
 * @file Banco_de_dados.hpp.
 * @brief Define as funções para gerar um banco de dados.
 */
#ifndef BANCO_DADOS_HPP
#define BANCO_DADOS_HPP

#include <sqlite3.h>
#include <fstream>
#include <sstream>
#include <iostream>

        /**
         * @class Banco_de_dados
         * @brief Responsável pela interação com o banco de Dados
         */
class Banco_de_dados {
    private:
        sqlite3* conexao = nullptr; ///< A conexão para o arquivo .bd.
        std::string caminho = "dados/banco_dados.db"; ///< Caminho ond se encontra o banco de dados.
    public:

         /**
         * @brief Metodo construtor do banco de dados.
         */
        Banco_de_dados(int banco); 

        /**
         * @brief Determina qual banco será usado
         * @param banco 1 representa o banco de dados padrão e 2 representa o banco de dados de teste
         */
        void mudarBanco(int banco);

         /**
         * @brief Metodo para abrir a conexao.
         */
        void abrir();

         /**
         * @brief Metodo para fechar a conexao.
         */
        void fechar();

        /**
         * @brief Metodo para executar um código sql.
         * @param sql é o código sql em string
         */
        void executar(const std::string& sql);

        /**
         * @brief Metodo para ler e executar um arquivo .sql.
         * @param caminhoArquivo é o caminho onde o arquivo se encontra
         */
        void executarArquivo(const std::string& caminhoArquivo);

        /**
         * @brief Metodo para obter a conexão do banco de dados
         * @return retorna o ponteiro da conexão
         */
        sqlite3* getConexao();

};

#endif