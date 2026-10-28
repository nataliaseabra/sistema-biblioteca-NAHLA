#include "Conexao_bd.hpp"

void Conexao_bd::inserirlivro(Livro& livro){
    NAHLAbd.abrir();

    const char* sql =
        "INSERT INTO livros (autor, pais, editora, ano, CDD, ISBN, quantidade_exemplares_total)"
        "VALUES (?, ?, ?, ?, ?, ?, ?);";


    sqlite3_stmt* comando = nullptr;

    int resultado = sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &comando,
        nullptr
    );

    sqlite3_bind_text(
        comando, 1, livro.get_autor().c_str(), -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        comando, 2, livro.get_pais().c_str(), -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        comando, 3, livro.get_editora().c_str(), -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_int(
        comando, 4, livro.get_ano()
    );

    sqlite3_bind_text(
        comando, 5, livro.get_CDD().c_str(), -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        comando, 6, livro.get_ISBN().c_str(), -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_int(
        comando, 7, livro.get_quantidade_disponivel()
    );

    sqlite3_step(comando);

    sqlite3_finalize(comando);
    NAHLAbd.fechar();

}

void Conexao_bd::removerlivro(Livro& livro){
    NAHLAbd.abrir();

    const char* sql =
        "DELETE FROM livros WHERE ISBN = ?;";


    sqlite3_stmt* comando = nullptr;

    int resultado = sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &comando,
        nullptr
    );

    sqlite3_bind_text(
        comando,
        1,
        livro.get_ISBN().c_str(),
        -1, 
        SQLITE_TRANSIENT
    );

    sqlite3_step(comando);

    sqlite3_finalize(comando);
    NAHLAbd.fechar();

}

void Conexao_bd::inserirUsuario(Usuario& Usuario){
    NAHLAbd.abrir();

    const char* sql =
        "INSERT INTO livros (id, login, senha, nome, penalizado, conta_ativa)"
        "VALUES (?, ?, ?, ?, ?, ?);";


    sqlite3_stmt* comando = nullptr;

    int resultado = sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &comando,
        nullptr
    );

    sqlite3_bind_int(
        comando, 1, Usuario.get_id()
    );

    sqlite3_bind_text(
        comando, 2, Usuario.get_login().c_str(), -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        comando, 3, Usuario.get_senha().c_str(), -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        comando, 4, Usuario.get_nome().c_str(), -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_int(
        comando, 5, Usuario.is_penalizado()
    );

    sqlite3_bind_int(
        comando, 6, Usuario.is_ativo()
    );

    sqlite3_step(comando);

    sqlite3_finalize(comando);
    NAHLAbd.fechar();

}