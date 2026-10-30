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

void Conexao_bd::inserirUsuario(Usuario& usuario){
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
        comando, 1, usuario.get_id()
    );

    sqlite3_bind_text(
        comando, 2, usuario.get_login().c_str(), -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        comando, 3, usuario.get_senha().c_str(), -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        comando, 4, usuario.get_nome().c_str(), -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_int(
        comando, 5, usuario.is_penalizado()
    );

    sqlite3_bind_int(
        comando, 6, usuario.is_ativo()
    );

    sqlite3_step(comando);

    sqlite3_finalize(comando);
    NAHLAbd.fechar();

}