#include "doctest.h"

#include "Bibliotecario.hpp"
// #include "Usuario.hpp"
#include "Validador.hpp"
#include "Acervo_Pessoas.hpp"
#include "Professor.hpp"

TEST_CASE("Testando criacao do Bibliotecario dependendo da validacao de seus dados"){
    SUBCASE("Dados validos, dever permitira criar o bibliotecario"){
        REQUIRE(Validador::validar_dados(13, "1234567891234", "1234567891234", "bibliotecariox") == true);

        Bibliotecario bibliotecario_teste(13, "1234567891234", "1234567891234", "bibliotecariox");
        CHECK(bibliotecario_teste.get_id() == 13);
        CHECK(bibliotecario_teste.get_nome() == "bibliotecariox");  //preciso q usuario tenha um get nome p poder acessar ele
    }
    SUBCASE("Dados invalidos, deve retornar falso e n permitir criar o bibliotecario"){
        REQUIRE(Validador::validar_dados(5, "1234567891234", "1234567891234", "bibliotecariox") == false);
    }
}

TEST_CASE("Testando o metodo concluir pedido"){
    Acervo_Livro::LimparAcervo();
    Bibliotecario bibliotecarioy(13, "1234567891234", "1234567891234", "bibliotecarioy"); 
    Livro l1("tituloy", "autory", "paisy", "editoray", 1900, "666.6", "1234568891234", 10);
    Livro iniciar_acervo("livro teste", "autorx", "paisx", "editorax", 1999, "cddx", "1234567891233", 5); //tem q vir antes do outro q quero add
    Acervo_Livro acervo(iniciar_acervo);
    acervo.InserirLivroAcervo(l1);
    int id_pedido = Gerenciador_Pedidos::solicitar_compra_de_livros(l1, 14, 20, bibliotecarioy.set_pedidos_realizados(), &bibliotecarioy);
    int indice_real = Gerenciador_Pedidos::obter_indice_pelo_id(id_pedido, bibliotecarioy.get_pedidos_realizados());

    SUBCASE("Status pedido foi aprovado e depois concluido"){
        bibliotecarioy.set_pedidos_realizados()[indice_real].status = "Aprovado";
        bibliotecarioy.atualizar_status_pedido(id_pedido, "Concluido");
        CHECK(bibliotecarioy.get_pedidos_realizados()[indice_real].status == "Concluido");
        bibliotecarioy.concluir_pedido(id_pedido, l1, acervo, bibliotecarioy.set_pedidos_realizados());
        CHECK(acervo.getListaAcervoLivro().size() == 2); //aq tem q ter 30 exemplares
        const Livro* livro_existe = acervo.BuscarLivro(l1.get_ISBN());
        REQUIRE(livro_existe != nullptr);
        CHECK(livro_existe->get_quantidade_exemplares_total() == 30);
    }
    SUBCASE("Status pedido aprovado e depois encerrado(nao concluiu)"){
        bibliotecarioy.set_pedidos_realizados()[indice_real].status = "Aprovado";
        bibliotecarioy.atualizar_status_pedido(id_pedido, "Encerrado");
        bibliotecarioy.concluir_pedido(id_pedido, l1, acervo, bibliotecarioy.set_pedidos_realizados());

        CHECK(bibliotecarioy.get_pedidos_realizados()[indice_real].status == "Encerrado");
        CHECK(bibliotecarioy.get_pedidos_realizados()[indice_real].motivo_pedido_nao_concluido.empty() == false);
        CHECK(acervo.getListaAcervoLivro().size() == 2); //acumula ;-;
    }
    SUBCASE("Status pedido recusado"){
        bibliotecarioy.set_pedidos_realizados()[indice_real].status = "Recusado";
        bibliotecarioy.atualizar_status_pedido(id_pedido, "Concluido"); 
        bibliotecarioy.concluir_pedido(id_pedido, l1, acervo, bibliotecarioy.set_pedidos_realizados());

        CHECK(bibliotecarioy.get_pedidos_realizados()[indice_real].status == "Finalizado");
        CHECK(bibliotecarioy.get_pedidos_realizados()[indice_real].motivo_pedido_recusado.empty() == false);
        CHECK(acervo.getListaAcervoLivro().size() == 2); //so o livro inical
    }
}

TEST_CASE("Testando o metodo catalogar livro, ela so cataloga se a concluir pedido permitir(ja testada acima)"){
    Acervo_Livro::LimparAcervo();
    Bibliotecario bibliotecarioy(13, "1234567891234", "1234567891234", "bibliotecarioy"); 
    Livro l1("tituloy", "autory", "paisy", "editoray", 1900, "666.6", "1234567891234", 10);
    Livro iniciar_acervo("livro teste", "autorx", "paisx", "editorax", 1999, "111.1", "1234567891233", 5); //tem q vir antes do outro q quero add
    Acervo_Livro acervo(iniciar_acervo);
    int id_pedido = Gerenciador_Pedidos::solicitar_compra_de_livros(l1, 14, 20, bibliotecarioy.set_pedidos_realizados(), &bibliotecarioy);
    int indice_real = Gerenciador_Pedidos::obter_indice_pelo_id(id_pedido, bibliotecarioy.get_pedidos_realizados());
    bibliotecarioy.set_pedidos_realizados()[indice_real].status = "Aprovado";
    bibliotecarioy.atualizar_status_pedido(id_pedido, "Concluido");
    bibliotecarioy.catalogar_livro(id_pedido, acervo, l1);
    CHECK(acervo.getListaAcervoLivro().size() == 2);
    SUBCASE("Tentar catalogar quando indice do pedido e invalido"){
        CHECK(acervo.getListaAcervoLivro().size() == 2);
        Livro teste("tituloy", "autory", "paisy", "editoray", 1900, "342.1", "1234567891111", 10);
        REQUIRE_THROWS_WITH(bibliotecarioy.catalogar_livro(15, acervo, teste), 
        "Erro: Pedido invalido ou nao concluído, nao e possivel catalogar");
        const Livro * livro_existe = acervo.BuscarLivro("1234567891111");
        CHECK(livro_existe == nullptr);
        CHECK(acervo.getListaAcervoLivro().size() == 2);
    }
    SUBCASE("Tentar catalogar quando o dono do pedido e invalido"){
        int tamanho_antes = acervo.getListaAcervoLivro().size();
        Livro teste("tituloy", "autory", "paisy", "editoray", 1900, "342.1", "1234567891111", 10);
        Professor professorx(12, "1234567891234", "1234", "professorx");
        int id = professorx.solicitar_compra_de_livros(teste, 20, 12, professorx);
        // int indice_real = Gerenciador_Pedidos::obter_indice_pelo_id(id, professorx.get_pedidos_realizados());
        int indice_global = Gerenciador_Pedidos::obter_indice_pelo_id(id, Gerenciador_Pedidos::get_pedidos_globais());
        Gerenciador_Pedidos::get_pedidos_globais_modificavel()[indice_global].dono_pedido = nullptr;
        CHECK(Gerenciador_Pedidos::get_pedidos_globais_modificavel()[indice_global].dono_pedido == nullptr);
        Gerenciador_Pedidos::get_pedidos_globais_modificavel()[indice_global].status = "Concluido";
        REQUIRE_THROWS_WITH(bibliotecarioy.catalogar_livro(id, acervo, teste), "Erro: Dono do pedido invalido");

        CHECK(acervo.BuscarLivro("1234567891111") == nullptr);
        CHECK(acervo.getListaAcervoLivro().size() == tamanho_antes);
    }
}

TEST_CASE("Teste conferir estoque do livro"){
    Acervo_Livro::LimparAcervo();
    Livro iniciar_acervo("tituloy", "autory", "paisy", "editoray", 1900, "342.1", "1234567891234", 10);
    Acervo_Livro acervo(iniciar_acervo);
    Bibliotecario bibliotecarioy(13, "1234567891234", "1234567891234", "bibliotecarioy");
    SUBCASE("O livro esta no acervo"){
        int qtd = bibliotecarioy.consultar_estoque_livro(iniciar_acervo, acervo);
        CHECK(qtd == iniciar_acervo.get_quantidade_exemplares_total());
    }
    SUBCASE("O livro nao esta no acervo"){
        Livro l1("titulow", "autorw", "paisw", "editoraw", 1999, "832.6", "1234567895230", 5);
        int qtd = bibliotecarioy.consultar_estoque_livro(l1, acervo);
        CHECK(qtd == -1);
    }
}


TEST_CASE("Testando livro danificado"){
    Acervo_Livro::LimparAcervo();
    Livro iniciar_acervo("tituloy", "autory", "paisy", "editoray", 1900, "342.1", "1234567891234", 10);
    Acervo_Livro acervo(iniciar_acervo);
    Professor professorx(12, "1234567891234", "1234", "professorx");
    Bibliotecario bibliotecarioy(13, "1234567891234", "1234567891234", "bibliotecarioy");
    ///MUDEI AQ DPS DO LELE
    Emprestimo emprestimo;
    emprestimo.id_emprestimo = 1;
    emprestimo.usuario = std::make_shared<Bibliotecario>(bibliotecarioy);
    emprestimo.livro = &iniciar_acervo;
    SUBCASE("Livro Amassado"){
        CHECK(professorx.is_penalizado() == false);
        bibliotecarioy.livro_danificado(iniciar_acervo.get_ISBN(), professorx, acervo, "Amassado", emprestimo);
        CHECK(professorx.is_penalizado() == true);
    }
    SUBCASE("Livro Molhado"){
        CHECK(professorx.is_penalizado() == false);
        bibliotecarioy.livro_danificado(iniciar_acervo.get_ISBN(), professorx, acervo, "Molhado", emprestimo);
        CHECK(professorx.is_penalizado() == true);
    }
    SUBCASE("Livro Paginas faltando"){
        CHECK(professorx.is_penalizado() == false);
        bibliotecarioy.livro_danificado(iniciar_acervo.get_ISBN(), professorx, acervo, "Paginas faltando", emprestimo);
        CHECK(professorx.is_penalizado() == true);
    }
    SUBCASE("Livro Inutilizavel"){
        CHECK(acervo.getListaAcervoLivro().size() == 1);
        CHECK(professorx.is_penalizado() == false);
        CHECK(professorx.is_ativo() == true);
        CHECK(iniciar_acervo.get_quantidade_exemplares_total() == 10);
        CHECK(iniciar_acervo.get_quantidade_disponivel() == 10);

        acervo.DiminuirQtdDisponivel(iniciar_acervo.get_ISBN(), 1); //p simular a acao de devolver o livro, q ja faz isso
        iniciar_acervo.set_quantidade_disponivel(iniciar_acervo.get_quantidade_disponivel()-1);
        bibliotecarioy.livro_danificado(iniciar_acervo.get_ISBN(), professorx, acervo, "Inutilizavel", emprestimo);
        CHECK(professorx.is_penalizado() == false); //n penaliza, vai so desativar a conta dele
        CHECK(professorx.is_ativo() == false);
        const Livro* livro_acervo = acervo.BuscarLivro(iniciar_acervo.get_ISBN()); 

        CHECK(livro_acervo->get_quantidade_exemplares_total() == 9); //so modifica o objeto do acervo ;-; e aq so remove da qtd total
        CHECK(livro_acervo->get_quantidade_disponivel() == 9); //ficou maior pq o devolver emprestimo do gerenciador q remove aqui
        CHECK(acervo.getListaAcervoLivro().size() == 1); //a qtd de tipos d livro continua igual
    }

    SUBCASE("Testando livro com estado invalido"){
        CHECK(professorx.is_penalizado() == false);
        REQUIRE_THROWS_WITH(bibliotecarioy.livro_danificado(iniciar_acervo.get_ISBN(), professorx, acervo, "     ", emprestimo),
    "Erro: Estado do livro invalido");
        CHECK(professorx.is_penalizado() == false);
    }
}

TEST_CASE("Testando metodo realizar emprestimo"){
    Acervo_Livro::LimparAcervo();
    std::shared_ptr <Usuario> professorx = std::make_shared<Professor>(12, "1234567891234", "1234", "professorx");
    Bibliotecario bibliotecariox(13, "1234567891234", "1234", "bibliotecariox");
    Livro iniciar_acervo("tituloy", "autory", "paisy", "editoray", 1900, "342.1", "1234567891234", 1);
    Acervo_Livro acervo(iniciar_acervo);
    SUBCASE("Pode pegar o livro, sem precisar lista de espera"){
        CHECK(professorx->is_penalizado() == false);
        int resultado = bibliotecariox.realizar_emprestimo(professorx, iniciar_acervo, acervo); 
        //como q esse emprestimo ta sendo salvo no vetor de emprestimos do usuario ali? pq adicionou recentemente ne, e como q 
        //fica a penalizacao se ja tiver penalizado o usuario? iria acumular a penalizacao? naquela funcao de criar penalizacao 
        //de gerenciador de emprestimos msm? q conferiria qual data de penalizacao e maior e atualiza isso no atributo do usuario
        // la
        CHECK(resultado > 0);
    }
    SUBCASE("Pode entrar na lista de espera"){
        int resultado1 = bibliotecariox.realizar_emprestimo(professorx, iniciar_acervo, acervo); //pegou normal, so tinha 1 unidade, 
        CHECK(resultado1 > 0);
        //ent prox entra lista espera
        std::shared_ptr <Usuario> usuariox = std::make_shared<Usuario>(10, "12222222222", "4321", "usuariox");
        int resultado2 = bibliotecariox.realizar_emprestimo(usuariox, iniciar_acervo, acervo);
        CHECK(resultado2 == 0);
        CHECK(iniciar_acervo.get_lista_espera().empty() == false); //conferir se add certo
    }
    SUBCASE("Usuario nao pode pegar livro emprestado"){
        professorx->set_penalizado(true);
        //o checar estoque livro olha se o livro ta no acervo tbm? ou so se tem disponiveis? 
        REQUIRE_THROWS_WITH(bibliotecariox.realizar_emprestimo(professorx, iniciar_acervo, acervo), 
        "Erro: Nao foi possivel realizar o emprestimo. Verifique se o usuario esta penalizado");
    }
    SUBCASE("Tentar pegar livro com usuario invalido"){
        // professorx = nullptr;
        std::shared_ptr <Usuario> prof = nullptr;
        REQUIRE_THROWS_WITH(bibliotecariox.realizar_emprestimo(prof, iniciar_acervo, acervo), "Erro: Usuario invalido");
    }
}

TEST_CASE("Testando metodo devolver livro"){
    Acervo_Livro::LimparAcervo();
    std::shared_ptr <Usuario> professorx = std::make_shared<Professor>(12, "1234567891234", "1234", "professorx");
    Bibliotecario bibliotecariox(13, "1234567891234", "1234", "bibliotecariox");
    Livro iniciar_acervo("tituloy", "autory", "paisy", "editoray", 1900, "342.1", "1234567891234", 10);
    Acervo_Livro acervo(iniciar_acervo);
    SUBCASE("Pode devolver o emprestimo"){
        int id = bibliotecariox.realizar_emprestimo(professorx, iniciar_acervo, acervo);
        Emprestimo* e = Gerenciador_Emprestimo::buscar_emprestimo(id);
        CHECK(e->ativo == true);
        bibliotecariox.devolver_emprestimo(professorx, acervo, "Regular", *e);
        CHECK(e->ativo == false);
    }
    // SUBCASE("Nao conseguiu devolver o emprestimo por usuario ter ficado nulo"){
    //     int id = bibliotecariox.realizar_emprestimo(professorx, iniciar_acervo);
    //     Emprestimo* e = Gerenciador_Emprestimo::buscar_emprestimo(id);
    //     // e->usuario = nullptr; //o q acontece c o emprestimo? vai ficar em andamento p smp? talvez chamar algo p percorrer
    //     // o map removendo os emprestimos c donos nulos??
    //     REQUIRE_THROWS_WITH(bibliotecariox.devolver_emprestimo(professorx, acervo, "Regular", *e), "Erro: Usuario invalido");
    //     CHECK(e->ativo == true);
    // }
    SUBCASE("Nao conseguir devolver o emprestimo mais de uma vez(invalido)"){
        int id = bibliotecariox.realizar_emprestimo(professorx, iniciar_acervo, acervo);
        Emprestimo* e = Gerenciador_Emprestimo::buscar_emprestimo(id);
        bibliotecariox.devolver_emprestimo(professorx, acervo, "Regular", *e);
        CHECK(e->ativo == false);
        REQUIRE_THROWS_WITH(bibliotecariox.devolver_emprestimo(professorx, acervo, "Regular", *e), "Erro: Emprestimo invalido");
    }
    // SUBCASE("Devolucao quando o livro e danificado"){} //TENHO Q FAZER AINDA !!!!!!!
}

TEST_CASE("Testando buscar usuario sistema"){
    Bibliotecario bibliotecariox(13, "1234567891234", "1234", "bibliotecariox");
    Bibliotecario bibliotecarioy(13, "1234567891233", "1234", "bibliotecarioy");
    Bibliotecario bibliotecarioz(13, "1234567891239", "1234", "bibliotecarioz");
    Bibliotecario b_fora_acervo(13, "1234567891234", "4321", "bibliotecariof");
    Acervo_Pessoas acervo_p;
    acervo_p.inserirUsuario(bibliotecariox);
    acervo_p.inserirUsuario(bibliotecarioy);
    acervo_p.inserirUsuario(bibliotecarioz);
    //preciso da qtd usuarios no acervo ;-;
    SUBCASE("Busca quando o usuario esta no acervo"){
        const Usuario* existe = bibliotecariox.buscar_usuario_sistema(13, "1234567891233", acervo_p);
        CHECK(existe != nullptr);
    }
    SUBCASE("Busca quando o usuario nao esta no acervo"){
        const Usuario* nao_existe = bibliotecariox.buscar_usuario_sistema(13, "1234567888888", acervo_p);
        CHECK(nao_existe == nullptr);
    }
} 

// TEST_CASE("Testando salvar registro livro"){} //falta implementacao, precisa de banco d dados, se e q vamos usar ainda

// TEST_CASE("Testando devolver emprestimo"){} 

