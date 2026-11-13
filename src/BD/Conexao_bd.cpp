#include "Conexao_bd.hpp"
#include "Conversor_Data.hpp"
#include "Acervo_Livro.hpp"
#include <memory>
#include "Gerenciador_Emprestimo.hpp"

Banco_de_dados Conexao_bd::NAHLAbd(1);

void Conexao_bd::usarBancoPadrao(){
    NAHLAbd.mudarBanco(1);
}

void Conexao_bd::usarBancoTeste(){
    NAHLAbd.mudarBanco(2);
}

void Conexao_bd::inicializarBanco(){

    NAHLAbd.abrir();

   NAHLAbd.executarArquivo("sql/Criar_tabelas.sql");

    NAHLAbd.fechar();
}


void Conexao_bd::inserirlivro(const Livro& livro){
    NAHLAbd.abrir();

    const char* sql =
        "INSERT INTO livros (autor, pais, editora, ano, CDD, ISBN, quantidade_exemplares_total, titulo, diretoriocapa, sinopse) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?);";


    sqlite3_stmt* comando = nullptr;

    int resultado = sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &comando,
        nullptr
    );

      if (resultado != SQLITE_OK) {
        sqlite3_finalize(comando);
        NAHLAbd.fechar();
        return;
    }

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
        comando, 7, livro.get_quantidade_exemplares_total()
    );

    sqlite3_bind_text(
        comando, 8, livro.get_titulo().c_str(), -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        comando, 9, livro.get_capa().c_str(), -1, SQLITE_TRANSIENT
    );
    sqlite3_bind_text(
        comando, 10, livro.get_sinopse().c_str(), -1, SQLITE_TRANSIENT
    );


    int resultado_step = sqlite3_step(comando);
    if (resultado_step != SQLITE_DONE) {
        // Tratar erro de inserção
    }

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
    if (resultado != SQLITE_OK) {
    std::cerr << "Erro ao preparar remocao: "
              << sqlite3_errmsg(NAHLAbd.getConexao())
              << '\n';

    sqlite3_finalize(comando);
    NAHLAbd.fechar();
    return;
    }
    sqlite3_bind_text(
        comando,
        1,
        livro.get_ISBN().c_str(),
        -1, 
        SQLITE_TRANSIENT
    );

    int resultado_step = sqlite3_step(comando);
    if (resultado_step != SQLITE_DONE) {
        std::cerr << "Erro ao remover livro: "
        << sqlite3_errmsg(NAHLAbd.getConexao())
        << '\n';
        }

    sqlite3_finalize(comando);
    NAHLAbd.fechar();

}

void Conexao_bd::inserirUsuario(const Usuario& usuario){
    NAHLAbd.abrir();

    const char* sql =
        "INSERT INTO usuariosNAHLA (id, login, senha, nome, penalizado, conta_ativa) "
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
        "preco_unitario = ?, "
        "diretoriocapa = ? "
        "sinopse = ?"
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
    sqlite3_bind_text(stmt, 10, livro.get_capa().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 11, livro.get_sinopse().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 12, livro.get_ISBN().c_str(), -1, SQLITE_TRANSIENT);

    sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    NAHLAbd.fechar();
}

void Conexao_bd::atualizarUsuario(const Usuario& usuario) {
    NAHLAbd.abrir();

    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "UPDATE usuariosNAHLA SET "
        "id = ?, "
        "senha = ?, "
        "nome = ?, "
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
    sqlite3_bind_text(stmt, 4, Conversor_Data::converterDataParaString(usuario.get_data_penalizacao_fim()).c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, usuario.get_login().c_str(), -1, SQLITE_TRANSIENT);
 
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
        "devolucao_solicitada = ?"
        "WHERE id = ?;";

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

    sqlite3_bind_int(stmt, 8, emprestimo.devolucao_solicitada ? 1 : 0);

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

void Conexao_bd::carregarUsuarios() {
    Acervo_Pessoas acervoPessoas;

    NAHLAbd.abrir();

    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "SELECT id, login, senha, nome "
        "FROM usuariosNAHLA;";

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
Livro Conexao_bd::lerLivro(sqlite3_stmt* stmt) {
        std::string ISBN = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        std::string titulo = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        std::string autor = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        std::string pais = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        std::string editora = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
        int ano = sqlite3_column_int(stmt, 5);
        std::string CDD = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6));
        int quantidade_exemplares_total = sqlite3_column_int(stmt, 7);
        int quantidade_disponivel = sqlite3_column_int(stmt, 8);
        double preco_unitario = sqlite3_column_double(stmt, 9);
        std::string capa = "";
        std::string sinopse = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.";
        if (sqlite3_column_type(stmt, 10) != SQLITE_NULL) {
            capa = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 10)
        );
        }
         if (sqlite3_column_type(stmt, 11) != SQLITE_NULL) {
            sinopse = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 11)
        );
    }
        Livro livro(titulo, autor, pais, editora, ano, CDD, ISBN, 10);
        livro.set_quantidade_disponivel(10);
        livro.set_preco_unitario(preco_unitario);
        livro.set_capa(capa);
        livro.set_sinopse(sinopse);
        
    return livro;
}

void Conexao_bd::carregarLivros(){
    NAHLAbd.abrir();
    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "SELECT * "
        "FROM livros;";
    
    sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &stmt,
        nullptr
    );
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        Livro primeiroLivro = lerLivro(stmt);

        Acervo_Livro acervo_livro(primeiroLivro);
        
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            Livro livro = lerLivro(stmt);
            acervo_livro.InserirLivroAcervo(livro);
        }
    }

    sqlite3_finalize(stmt);
    NAHLAbd.fechar();
}

std::shared_ptr<Usuario> Conexao_bd::verificarUsuarioUFMG(const std::string login){
    NAHLAbd.abrir();
    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "SELECT * "
        "FROM usuariosUFMG "
        "WHERE login = ?";

    int resultado = sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &stmt,
        nullptr
    );

    if(resultado != SQLITE_OK){
        std::cerr << "Erro ao preparar UFMG: "
                  << sqlite3_errmsg(NAHLAbd.getConexao())
                  << '\n';

        NAHLAbd.fechar();
        return nullptr;
    }

    sqlite3_bind_text(
        stmt, 1,
        login.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    int check = sqlite3_step(stmt);

    if(check == SQLITE_DONE){
        sqlite3_finalize(stmt);
        NAHLAbd.fechar();
        return nullptr;
    }
    else if (check == SQLITE_ROW) {
    std::string loginencontrado = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
    int idencontrado = sqlite3_column_int(stmt, 1); 
    std::string nomeencontrado = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)); 

    std::shared_ptr<Usuario> usuarioencontrado(new Usuario(idencontrado,loginencontrado,loginencontrado,nomeencontrado));
    if(idencontrado == 10 || idencontrado == 11 || idencontrado == 14){
        usuarioencontrado = std::shared_ptr<Usuario>(new Usuario(idencontrado, loginencontrado, loginencontrado, nomeencontrado));
    }
    else if(idencontrado == 12){
        usuarioencontrado = std::shared_ptr<Usuario>(new Professor(idencontrado, loginencontrado, loginencontrado, nomeencontrado));
    }
    else if(idencontrado == 13){
        usuarioencontrado = std::shared_ptr<Usuario>(new Bibliotecario(idencontrado, loginencontrado, loginencontrado, nomeencontrado));
    }
    sqlite3_finalize(stmt);
    NAHLAbd.fechar();
    return usuarioencontrado;
    }
    else { 
    std::cerr << "Erro ao consultar usuario UFMG: "<< std::endl;
    
    sqlite3_finalize(stmt);
    NAHLAbd.fechar();
    return nullptr;
    }
}

std::shared_ptr<Usuario> Conexao_bd::verificarUsuarioNAHLA(const std::string login){
    NAHLAbd.abrir();
    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "SELECT * "
        "FROM usuariosNAHLA "
        "WHERE login = ?";

     int resultado = sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &stmt,
        nullptr
    );

    if(resultado != SQLITE_OK){
         std::cerr << "ERRO AO PREPARAR: "
                  << sqlite3_errmsg(NAHLAbd.getConexao())
                  << '\n';

        NAHLAbd.fechar();
        return nullptr;
    }

    sqlite3_bind_text(
        stmt, 1,
        login.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    int check = sqlite3_step(stmt);

     std::cerr << "LOGIN CONSULTADO: " << login << '\n';
    std::cerr << "RESULTADO SQLITE: " << check << '\n';


    if(check == SQLITE_ROW){
        std::cerr << "USUARIO JA EXISTE NO NAHLA!\n";
        std::string loginexistente = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        int idexistente = sqlite3_column_int(stmt, 1); 
        std::string senhaexistente = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        std::string nomeexistente = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)); 
        bool penalizadoexistente = sqlite3_column_int(stmt, 4);
        Data data_penalizacao_fim_existente{};
        if(sqlite3_column_type(stmt, 5) != SQLITE_NULL){
           data_penalizacao_fim_existente = Conversor_Data::converterStringParaData(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
        }
         bool conta_ativa_existente = sqlite3_column_int(stmt, 6);
         std::shared_ptr<Usuario> auxexistente;
        if(idexistente == 10 || idexistente == 11 || idexistente == 14){
            auxexistente = std::shared_ptr<Usuario>(new Usuario(idexistente, loginexistente, senhaexistente, nomeexistente));
        }
        else if(idexistente == 12){
            auxexistente = std::shared_ptr<Usuario>(new Professor(idexistente, loginexistente, senhaexistente, nomeexistente));
        }
        else if(idexistente == 13){
            auxexistente = std::shared_ptr<Usuario>(new Bibliotecario(idexistente, loginexistente, senhaexistente, nomeexistente));
        }
        
        auxexistente->set_penalizado(penalizadoexistente);
        auxexistente->set_data_penalizacao_fim(data_penalizacao_fim_existente);
        auxexistente->set_conta_ativa(conta_ativa_existente);

        sqlite3_finalize(stmt);
        NAHLAbd.fechar();
        return auxexistente;
    }
    else if(check == SQLITE_DONE){
        std::cerr << "USUARIO NAO ENCONTRADO NO NAHLA!\n";
        sqlite3_finalize(stmt);
        NAHLAbd.fechar();
        std::shared_ptr<Usuario> aux =  Conexao_bd::verificarUsuarioUFMG(login);
        if(aux == nullptr)
            return nullptr;
        else{
            Conexao_bd::inserirUsuario(*aux);
            return aux;
        }
    }
    else{
        std::cerr << "ERRO NA CONSULTA: "
                  << sqlite3_errmsg(NAHLAbd.getConexao())
                  << '\n';
    }
    sqlite3_finalize(stmt);
    NAHLAbd.fechar();
return nullptr;

}

void Conexao_bd::carregarListaEspera() {
    Acervo_Livro acervoLivro;
    Acervo_Pessoas acervoPessoas;

    NAHLAbd.abrir();

    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "SELECT emEspera.livro_isbn, usuarios.login, usuarios.id"
        "FROM emEspera"
        "INNER JOIN usuarios"
        "ON emEspera.usuario_login = usuarios.login;";

    sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &stmt,
        nullptr
    );
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        std::string ISBN = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 0)
        );

        std::string login = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 1)
        );

        int id = sqlite3_column_int(stmt, 2);

        auto it = acervoLivro.getListaAcervoLivro().find(ISBN);

        if (it == acervoLivro.getListaAcervoLivro().end()){
            continue;
        }
        
        Livro livro = it->second;

        Usuario* usuario = acervoPessoas.buscarUsuario(login, id);

        usuario -> inserir_livro(livro);

        std::shared_ptr<Usuario> usuario_ptr(usuario, [](Usuario*) {});
        Gerenciador_Emprestimo::adicionar_reservas(usuario_ptr, livro);
        livro.get_lista_espera_modificavel().push_back(usuario_ptr);
    }

    sqlite3_finalize(stmt);
    
    NAHLAbd.fechar();
}

void Conexao_bd::adicionarListaEspera(const std::string& ISBN, const std::string& login) {
    NAHLAbd.abrir();

    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "INSERT INTO emEspera (livro_isbn, usuario_login) "
        "VALUES (?, ?);";

    sqlite3_prepare_v2(NAHLAbd.getConexao(), sql, -1, &stmt, nullptr);

    sqlite3_bind_text(stmt, 1, ISBN.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, login.c_str(), -1, SQLITE_TRANSIENT);

    sqlite3_step(stmt);

    sqlite3_finalize(stmt);
    NAHLAbd.fechar();
}

void Conexao_bd::removerListaEspera(const std::string& ISBN, const std::string& login) {
    NAHLAbd.abrir();

    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "DELETE FROM emEspera "
        "WHERE livro_isbn = ? AND usuario_login = ?;";

    sqlite3_prepare_v2(NAHLAbd.getConexao(), sql, -1, &stmt, nullptr);

    sqlite3_bind_text(stmt, 1, ISBN.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, login.c_str(), -1, SQLITE_TRANSIENT);

    sqlite3_step(stmt);

    sqlite3_finalize(stmt);
    NAHLAbd.fechar();
}

void Conexao_bd::carregarEmprestimos(){

    Acervo_Livro acervoLivro;
    Acervo_Pessoas acervoPessoas;

    NAHLAbd.abrir();

    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "SELECT emprestimos.id_emprestimo, emprestimos.usuario_login, usuarios.id, emprestimos.livro_isbn, emprestimos.data_emprestimo, emprestimos.data_devolucao, "
        "emprestimos.data_devolucao_real, emprestimos.ativo, emprestimos.livro_danificado, emprestimos.devolucao_solicitada"
        "FROM emprestimos "
        "INNER JOIN usuarios "
        "ON emprestimos.usuario_login = usuarios.login;";

    sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &stmt,
        nullptr
    );
    while (sqlite3_step(stmt) == SQLITE_ROW) {

        int id_emprestimo = sqlite3_column_int(stmt, 0);

        std::string login = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));

        int id_usuario = sqlite3_column_int(stmt, 2);

        std::string ISBN = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

        std::string data_emprestimo = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));

        std::string data_devolucao = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));

        std::string data_devolucao_real;

        if (sqlite3_column_type(stmt, 6) != SQLITE_NULL) {
            data_devolucao_real = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6));
        }

        bool ativo = sqlite3_column_int(stmt, 7);
        bool livro_danificado = sqlite3_column_int(stmt, 8);
        bool devolucao_solicitada = sqlite3_column_int(stmt, 8);

        Usuario* usuario = acervoPessoas.buscarUsuario(login, id_usuario);

        const Livro* livro = acervoLivro.BuscarLivro(ISBN);

        if (livro == nullptr) {
            continue;
        }

        
        Emprestimo* emprestimo = new Emprestimo();

        emprestimo->id_emprestimo = id_emprestimo;

        emprestimo->usuario = std::shared_ptr<Usuario>(usuario, [](Usuario*) {});

        emprestimo->livro = const_cast<Livro*>(livro);

        emprestimo->data_Emprestimo = Conversor_Data::converterStringParaData(data_emprestimo);

        emprestimo->data_Devolucao = Conversor_Data::converterStringParaData(data_devolucao);

        if (!data_devolucao_real.empty()) {
            emprestimo->data_Devolucao_Real = Conversor_Data::converterStringParaData(data_devolucao_real);
        }

        emprestimo->ativo = ativo;
        emprestimo->livro_danificado = livro_danificado;
        emprestimo->devolucao_solicitada = devolucao_solicitada;

        
        Gerenciador_Emprestimo::adicionar_emprestimos(*emprestimo);

       
        usuario->inserir_historico_emprestimo(*emprestimo);
    }

    sqlite3_finalize(stmt);
    NAHLAbd.fechar();
}

void Conexao_bd::carregarPedidos() {

    Acervo_Livro acervoLivro;
    Acervo_Pessoas acervoPessoas;

    NAHLAbd.abrir();

    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "SELECT pedidos.id_pedido, pedidos.livro_isbn, "
        "pedidos.quantidade, pedidos.preco_total, "
        "pedidos.status, pedidos.motivo_pedido_recusado, "
        "pedidos.motivo_pedido_nao_concluido, "
        "pedidos.funcionario_login, usuarios.id,"
        "pedidos.ja_catalogado,"
        "FROM pedidos "
        "INNER JOIN usuarios "
        "ON pedidos.funcionario_login = usuarios.login;";

    sqlite3_prepare_v2(
        NAHLAbd.getConexao(),
        sql,
        -1,
        &stmt,
        nullptr
    );

    while (sqlite3_step(stmt) == SQLITE_ROW) {

        int id_pedido = sqlite3_column_int(stmt, 0);

        std::string ISBN = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));

        int quantidade = sqlite3_column_int(stmt, 2);

        double preco_total = sqlite3_column_double(stmt, 3);

        std::string status = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));

        std::string motivo_recusado;
        if (sqlite3_column_type(stmt, 5) != SQLITE_NULL) {
            motivo_recusado = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));
        }

        std::string motivo_nao_concluido;
        if (sqlite3_column_type(stmt, 6) != SQLITE_NULL) {
            motivo_nao_concluido = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6));
        }

        std::string funcionario_login = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7));

        int id_funcionario = sqlite3_column_int(stmt, 8);

        bool ja_catalogado = sqlite3_column_int(stmt, 9);

        const Livro* livro = acervoLivro.BuscarLivro(ISBN);

        if (livro == nullptr) {
            continue;
        }

        Usuario* usuario = acervoPessoas.buscarUsuario(funcionario_login, id_funcionario);

        Professor* professor = dynamic_cast<Professor*>(usuario);
        Bibliotecario* bibliotecario = dynamic_cast<Bibliotecario*>(usuario);

        SolicitacaoCompra* pedido;

        if (professor != nullptr){
            pedido->dono_pedido = professor;
        } else {
            pedido->dono_pedido = bibliotecario;
        }

        pedido->id_pedido = id_pedido;
        pedido->livro = *livro;
        pedido->motivo_pedido_nao_concluido = motivo_nao_concluido;
        pedido->motivo_pedido_recusado = motivo_recusado;
        pedido->preco_total = preco_total;
        pedido->quantidade = quantidade;
        pedido->status = status;
        pedido->ja_catalogado = ja_catalogado;

        Gerenciador_Pedidos::adicionar_pedido_vetor(*pedido);

        if (professor != nullptr){
            professor->set_pedidos_realizados().push_back(*pedido);
        } else {
            bibliotecario->set_pedidos_realizados().push_back(*pedido);
        }
    }

    sqlite3_finalize(stmt);
    NAHLAbd.fechar();
}

void Conexao_bd::alimentarListas(){
    carregarUsuarios();
    carregarLivros();
    carregarEmprestimos();
    carregarListaEspera();
    carregarPedidos();
}

void Conexao_bd::limparBancoDados() {
    NAHLAbd.abrir();

    sqlite3* conexao = NAHLAbd.getConexao();

    sqlite3_exec(conexao, "BEGIN TRANSACTION;", nullptr, nullptr, nullptr);

    const char* sql =
        "DELETE FROM emEspera;"
        "DELETE FROM emprestimos;"
        "DELETE FROM pedidos;"
        "DELETE FROM livros;"
        "DELETE FROM usuarios;";

    char* erro = nullptr;

    int resultado = sqlite3_exec(
        conexao,
        sql,
        nullptr,
        nullptr,
        &erro
    );

    if (resultado == SQLITE_OK) {
        sqlite3_exec(conexao, "COMMIT;", nullptr, nullptr, nullptr);
    }
    else {
        sqlite3_exec(conexao, "ROLLBACK;", nullptr, nullptr, nullptr);

        std::string mensagem = erro ? erro : "Erro ao limpar banco de dados";

        sqlite3_free(erro);
        NAHLAbd.fechar();

        throw std::runtime_error(mensagem);
    }

    NAHLAbd.fechar();
}