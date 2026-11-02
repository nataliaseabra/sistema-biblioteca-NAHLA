#include "Banco_de_dados.hpp"
#include <fstream>
#include <sstream>
#include <iostream>


Banco_de_dados::Banco_de_dados() {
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
    sqlite3_exec(conexao, sql.c_str(), nullptr, nullptr, nullptr);

// if (resultado == SQLITE_OK) {
//     std::cout << "Comando executado com sucesso!\n";
// } else {
//     std::cout << "Erro ao executar o comando SQL.\n";
// }
}

void Banco_de_dados::executarArquivo(const std::string &caminhoArquivo){
    std::ifstream Arquivo(caminhoArquivo);

    std::stringstream Arquivo_legivel;

    Arquivo_legivel << Arquivo.rdbuf();

    executar(Arquivo_legivel.str());
}

sqlite3* Banco_de_dados::getConexao(){
    return this -> conexao;
}