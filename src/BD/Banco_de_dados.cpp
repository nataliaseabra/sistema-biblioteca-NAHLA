#include "Banco_de_dados.hpp"
#include <fstream>
#include <sstream>
#include <iostream>


Banco_de_dados::Banco_de_dados(int banco) {
    if (banco == 1){
        this->caminho = "dados/banco_dados.db";
    } else if (banco == 2){
        this->caminho = "dados/banco_dados_teste.db";
    }
}

void Banco_de_dados::mudarBanco(int banco) {
    if (banco == 1){
        this->caminho = "dados/banco_dados.db";
    } else if (banco == 2){
        this->caminho = "dados/banco_dados_teste.db";
    }
}
void Banco_de_dados::abrir(){
    sqlite3_open(caminho.c_str(), &conexao);

    sqlite3_exec(
        conexao,
        "PRAGMA foreign_keys = ON;",
        nullptr,
        nullptr,
        nullptr
    );
}

void Banco_de_dados::fechar(){
    sqlite3_close(conexao);
}

void Banco_de_dados::executar(const std::string& sql){
    char* mensagemErro = nullptr;
    
    int resultado = sqlite3_exec(conexao, sql.c_str(), nullptr, nullptr, nullptr);
     if(resultado != SQLITE_OK){

        std::cerr << "ERRO AO EXECUTAR SQL: "
                  << mensagemErro << '\n';

        sqlite3_free(mensagemErro);
    }
    else{
        std::cout << "SQL EXECUTADO COM SUCESSO!\n";
    }


// if (resultado == SQLITE_OK) {
//     std::cout << "Comando executado com sucesso!\n";
// } else {
//     std::cout << "Erro ao executar o comando SQL.\n";
// }
}

void Banco_de_dados::executarArquivo(const std::string &caminhoArquivo){
    std::ifstream Arquivo(caminhoArquivo);

    if(!Arquivo.is_open()){
        std::cerr << "ERRO: nao foi possivel abrir o arquivo SQL: "
                  << caminhoArquivo << '\n';
        return;
    }

    std::stringstream Arquivo_legivel;

    Arquivo_legivel << Arquivo.rdbuf();

    executar(Arquivo_legivel.str());

     std::cout << "Arquivo SQL encontrado e enviado para execucao!\n";
}

sqlite3* Banco_de_dados::getConexao(){
    return this -> conexao;
}