#ifndef BANCO_DADOS_HPP
#define BANCO_DADOS_HPP

#include <sqlite3.h>

class Banco_de_dados {
    private:
        sqlite3* conexao = nullptr;
        std::string caminho = "dados/banco_dados.db";
    public:
        Banco_de_dados();

        void abrir();

        void fechar();

        void executar(const std::string& sql);

        void executarArquivo(const std::string& caminhoArquivo);

        sqlite3* getConexao();

};

#endif