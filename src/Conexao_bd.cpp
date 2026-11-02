#include "Conexao_bd.hpp"
#include "Conversor_Data.hpp"
#include "Acervo_Livro.hpp"

void Conexao_bd::inserirlivro(const Livro& livro){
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

void Conexao_bd::inserirUsuario(const Usuario& usuario){
    NAHLAbd.abrir();

    const char* sql =
        "INSERT INTO usuarioNAHLA (id, login, senha, nome, penalizado, conta_ativa)"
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

void Conexao_bd::InserirEmprestimo(const Emprestimo& emprestimo) {
    NAHLAbd.abrir();

    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "INSERT INTO emprestimos ("
        "usuario_login, "
        "livro_isbn, "
        "data_emprestimo, "
        "data_devolucao, "
        "data_devolucao_real, "
        "ativo, "
        "livro_danificado"
        ") VALUES (?, ?, ?, ?, ?, ?, ?);";

    sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &stmt,
        nullptr
    );

    sqlite3_bind_text(
        stmt, 1,
        emprestimo.usuario->get_login().c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt, 2,
        emprestimo.livro->get_ISBN().c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    std::string dataEmprestimo = Conversor_Data::converterDataParaString(emprestimo.data_Emprestimo);

    std::string dataDevolucao = Conversor_Data::converterDataParaString(emprestimo.data_Devolucao);

    sqlite3_bind_text(
        stmt, 3,
        dataEmprestimo.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt, 4,
        dataDevolucao.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    // O empréstimo ainda não foi devolvido.
    sqlite3_bind_null(stmt, 5);

    sqlite3_bind_int(stmt, 6, emprestimo.ativo ? 1 : 0);

    sqlite3_bind_int(stmt, 7, emprestimo.livro_danificado ? 1 : 0);

    sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    NAHLAbd.fechar();
}

void Conexao_bd::inserirPedido(const SolicitacaoCompra& pedido) {
    NAHLAbd.abrir();

    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "INSERT INTO pedidos ("
        "id_pedido, "
        "livro_isbn, "
        "quantidade, "
        "preco_total, "
        "status, "
        "motivo_pedido_recusado, "
        "motivo_pedido_nao_concluido, "
        "funcionario_login"
        ") VALUES (?, ?, ?, ?, ?, ?, ?, ?);";

    sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &stmt,
        nullptr
    );

    sqlite3_bind_int(stmt, 1, pedido.id_pedido);

    sqlite3_bind_text(
        stmt, 2,
        pedido.livro.get_ISBN().c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_int(stmt, 3, pedido.quantidade);

    sqlite3_bind_double(stmt, 4, pedido.preco_total);

    sqlite3_bind_text(
        stmt, 5,
        pedido.status.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt, 6,
        pedido.motivo_pedido_recusado.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt, 7,
        pedido.motivo_pedido_nao_concluido.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt, 8,
        pedido.dono_pedido->get_login().c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    NAHLAbd.fechar();
}

void Conexao_bd::atualizarLivro(const Livro& livro) {
    NAHLAbd.abrir();

    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "UPDATE livros SET "
        "titulo = ?, "
        "autor = ?, "
        "pais = ?, "
        "editora = ?, "
        "ano = ?, "
        "CDD = ?, "
        "quantidade_exemplares_total = ?, "
        "quantidade_disponivel = ?, "
        "preco_unitario = ? "
        "WHERE ISBN = ?;";

    sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &stmt,
        nullptr
    );

    sqlite3_bind_text(stmt, 1, livro.get_titulo().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, livro.get_autor().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, livro.get_pais().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, livro.get_editora().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 5, livro.get_ano());
    sqlite3_bind_text(stmt, 6, livro.get_CDD().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 7, livro.get_quantidade_exemplares_total());
    sqlite3_bind_int(stmt, 8, livro.get_quantidade_disponivel());
    sqlite3_bind_double(stmt, 9, livro.get_preco_unitario());
    sqlite3_bind_text(stmt, 10, livro.get_ISBN().c_str(), -1, SQLITE_TRANSIENT);

    sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    NAHLAbd.fechar();
}

void Conexao_bd::atualizarUsuario(const Usuario& usuario) {
    NAHLAbd.abrir();

    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "UPDATE usuarios SET "
        "id = ?, "
        "senha = ?, "
        "nome = ? "
        "data_penalizacao_fim = ? "
        "WHERE login = ?;";

    sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &stmt,
        nullptr
    );

    sqlite3_bind_int(stmt, 1, usuario.get_id());
    sqlite3_bind_text(stmt, 2, usuario.get_senha().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, usuario.get_nome().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, usuario.get_login().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, Conversor_Data::converterDataParaString(usuario.get_data_penalizacao_fim()).c_str(), -1, SQLITE_TRANSIENT);

    sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    NAHLAbd.fechar();
}

void Conexao_bd::atualizarEmprestimo(const Emprestimo& emprestimo) {
    NAHLAbd.abrir();

    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "UPDATE emprestimos SET "
        "usuario_login = ?, "
        "livro_isbn = ?, "
        "data_emprestimo = ?, "
        "data_devolucao = ?, "
        "data_devolucao_real = ?, "
        "ativo = ?, "
        "livro_danificado = ? "
        "WHERE id_emprestimo = ?;";

    sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &stmt,
        nullptr
    );

    sqlite3_bind_text(
        stmt, 1,
        emprestimo.usuario->get_login().c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt, 2,
        emprestimo.livro->get_ISBN().c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    std::string dataEmprestimo = Conversor_Data::converterDataParaString(emprestimo.data_Emprestimo);

    std::string dataDevolucao = Conversor_Data::converterDataParaString(emprestimo.data_Devolucao);

    sqlite3_bind_text(
        stmt, 3,
        dataEmprestimo.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt, 4,
        dataDevolucao.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    if (emprestimo.ativo) {
        sqlite3_bind_null(stmt, 5);
    } else {
        std::string dataDevolucaoReal = Conversor_Data::converterDataParaString(emprestimo.data_Devolucao_Real);

        sqlite3_bind_text(
            stmt, 5,
            dataDevolucaoReal.c_str(),
            -1,
            SQLITE_TRANSIENT
        );
    }

    sqlite3_bind_int(stmt, 6, emprestimo.ativo ? 1 : 0);

    sqlite3_bind_int(stmt, 7, emprestimo.livro_danificado ? 1 : 0);

    sqlite3_bind_int(stmt, 8, emprestimo.id_emprestimo);

    sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    NAHLAbd.fechar();
}

void Conexao_bd::atualizarPedido(const SolicitacaoCompra& pedido) {
    NAHLAbd.abrir();

    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "UPDATE pedidos SET "
        "livro_isbn = ?, "
        "quantidade = ?, "
        "preco_total = ?, "
        "status = ?, "
        "motivo_pedido_recusado = ?, "
        "motivo_pedido_nao_concluido = ?, "
        "funcionario_login = ? "
        "WHERE id_pedido = ?;";

    sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &stmt,
        nullptr
    );

    sqlite3_bind_text(
        stmt, 1,
        pedido.livro.get_ISBN().c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_int(stmt, 2, pedido.quantidade);

    sqlite3_bind_double(stmt, 3, pedido.preco_total);

    sqlite3_bind_text(
        stmt, 4,
        pedido.status.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt, 5,
        pedido.motivo_pedido_recusado.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt, 6,
        pedido.motivo_pedido_nao_concluido.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt, 7,
        pedido.dono_pedido->get_login().c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_int(stmt, 8, pedido.id_pedido);

    sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    NAHLAbd.fechar();
}

void Conexao_bd::carregarUsuarios(Acervo_Pessoas& acervoPessoas) {
    NAHLAbd.abrir();

    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "SELECT id, login, senha, nome "
        "FROM usuarios;";

    sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &stmt,
        nullptr
    );

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);

        std::string login = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 1)
        );

        std::string senha = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 2)
        );

        std::string nome = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 3)
        );

        if (id == 10 || id == 11 || id == 14) {
            Usuario usuario(id, login, senha, nome);
            acervoPessoas.inserirUsuario(usuario);
        }
        else if (id == 12) {
            Professor professor(id, login, senha, nome);
            acervoPessoas.inserirUsuario(professor);
        }
        else if (id == 13) {
            Bibliotecario bibliotecario(id, login, senha, nome);
            acervoPessoas.inserirUsuario(bibliotecario);
        }
    }

    sqlite3_finalize(stmt);

    NAHLAbd.fechar();
}

std::unique_ptr<Usuario> Conexao_bd::verificarUsuario(const std::string login){
    NAHLAbd.abrir();
    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "SELECT 1 "
        "FROM usuariosUFMG"
        "WHERE login = ?";

     sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &stmt,
        nullptr
    );

    sqlite3_bind_text(
        stmt, 1,
        login.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    int check = sqlite3_step(stmt);

    sqlite3_finalize(stmt);

       
    if(check == SQLITE_DONE){
        NAHLAbd.fechar();
        return nullptr;
    }

        const char* sql =
        "SELECT *"
        "FROM usuariosUFMG"
        "WHERE login = ?";

         std::string login = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 0)
        );
        int id = sqlite3_column_int(stmt, 1); 

         std::string nome = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 2)
        ); 

        std::unique_ptr<Usuario> usuarioencontrado = std::make_unique<Usuario>(id,login,login,nome);

NAHLAbd.fechar();
return usuarioencontrado;
}