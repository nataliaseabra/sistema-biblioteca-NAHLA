#ifndef TEST_GERENCIADOR_EMPRESTIMO_H
#define TEST_GERENCIADOR_EMPRESTIMO_H

#include <vector>
#include <stdexcept>
#include "doctest.h"
#include "Bibliotecario.hpp"
#include "Acervo_Livro.hpp"
#include "Professor.hpp"
#include "Livro.hpp"
#include "Usuario.hpp"
#include "Gerenciador_Emprestimo.hpp"

TEST_CASE("Testando função que permite o empréstimo para usuário penalizado ou não") {
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Acervo_Livro::LimparAcervo();
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario>(11, "2026000001", "senha", "Joao");
    std::shared_ptr<Usuario> a2 = std::make_shared<Usuario>(10, "2026000001", "senha", "Maria");

    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Livro l2("Titulo2", "Autor2", "Pais2", "Editora2", 2026, "CDD2", "ISBN2", 7);
    Livro l3("Titulo3", "Autor3", "Pais3", "Editora3", 2026, "CDD3", "ISBN3", 7);
    Livro l4("Titulo4", "Autor4", "Pais4", "Editora4", 2026, "CDD4", "ISBN4", 7);
    Livro l5("Titulo5", "Autor5", "Pais5", "Editora5", 2026, "CDD5", "ISBN5", 7);
    Livro l6("Titulo6", "Autor6", "Pais6", "Editora6", 2026, "CDD6", "ISBN6", 7);
    Livro l7("Titulo7", "Autor7", "Pais7", "Editora7", 2026, "CDD7", "ISBN7", 7);

    Acervo_Livro acervo1(l1);
    Acervo_Livro acervo2(l2);
    Acervo_Livro acervo3(l3);
    Acervo_Livro acervo4(l4);
    Acervo_Livro acervo5(l5);
    Acervo_Livro acervo6(l6);
    Acervo_Livro acervo7(l7);

    SUBCASE("Usuário inserido é inexistente: deve lançar uma exceção"){
        std::shared_ptr<Usuario> u1 = nullptr;
        REQUIRE_THROWS_AS(Gerenciador_Emprestimo::permitir_emprestimo(u1), std::invalid_argument);
        REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::permitir_emprestimo(u1), "Erro: Esse usuário não existe.");
    }
    SUBCASE("Usuario não penalizado: pode pegar empréstimo"){
        CHECK(a1->is_penalizado() == false);
        CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a1) == true);
    }
    SUBCASE("Usuario penalizado: não pode pegar empréstimo"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);

        emprestimo->data_Devolucao = std::chrono::system_clock::now() - std::chrono::hours(3*24);
        emprestimo->data_Emprestimo = emprestimo->data_Devolucao - std::chrono::hours(14*24);
        emprestimo->data_Devolucao_Real = std::chrono::system_clock::now();

        REQUIRE(Gerenciador_Emprestimo::checar_atraso(*emprestimo));

        Gerenciador_Emprestimo::criar_penalizacao(*a1, *emprestimo);

        CHECK(a1->is_penalizado());
        CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a1) == false);

    }
    SUBCASE("Usuário não penalizado que ainda não pegou seu limite máximo de livros."){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);
        REQUIRE(id > 0);

        CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a1));

    }SUBCASE("Usuário não penalizado, mas que já pegou seu limite máximo de livros."){
        SUBCASE("Usuário com id 11 ou 14"){
            int id1 = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l1, acervo1);
            int id2 = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l2, acervo2);
            int id3 = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l3, acervo3);
            int id4 = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l4, acervo4);
            int id5 = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l5, acervo5);

            REQUIRE(id1 > 0);
            REQUIRE(id2 > 0);
            REQUIRE(id3 > 0);
            REQUIRE(id4 > 0);
            REQUIRE(id5 > 0);

            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a1) == false);
        }
        SUBCASE("Usuário com id 10, 12 ou 13"){
            int id1 = Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l1, acervo1);
            int id2 = Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l2, acervo2);
            int id3 = Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l3, acervo3);
            int id4 = Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l4, acervo4);
            int id5 = Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l5, acervo5);
            int id6 = Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l6, acervo6);
            int id7 = Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l7, acervo7);

            REQUIRE(id1 > 0);
            REQUIRE(id2 > 0);
            REQUIRE(id3 > 0);
            REQUIRE(id4 > 0);
            REQUIRE(id5 > 0);
            REQUIRE(id6 > 0);
            REQUIRE(id7 > 0);
        
            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a2) == false);
        }
    }
}

TEST_CASE("Testando função que realiza o ato de pegar o empréstimo para o usuário") {
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Acervo_Livro::LimparAcervo();
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");//aluno grad
    std::shared_ptr<Usuario> a2 = std::make_shared<Usuario> (10, "2026000001", "senha", "Maria");//aluno pós

    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Livro l2("Titulo2", "Autor2", "Pais2", "Editora2", 2026, "CDD2", "ISBN2", 7);
    Livro l3("Titulo3", "Autor3", "Pais3", "Editora3", 2026, "CDD3", "ISBN3", 7);
    Livro l4("Titulo4", "Autor4", "Pais4", "Editora4", 2026, "CDD4", "ISBN4", 7);
    Livro l5("Titulo5", "Autor5", "Pais5", "Editora5", 2026, "CDD5", "ISBN5", 7);
    Livro l6("Titulo6", "Autor6", "Pais6", "Editora6", 2026, "CDD6", "ISBN6", 7);
    Livro l7("Titulo7", "Autor7", "Pais7", "Editora7", 2026, "CDD7", "ISBN7", 7);
    Livro l8("Titulo8", "Autor8", "Pais8", "Editora8", 2026, "CDD8", "ISBN8", 7);
    Livro l9("Titulo9", "Autor9", "Pais9", "Editora9", 2026, "CDD9", "ISBN9", 0);

    Acervo_Livro acervo1(l1);
    Acervo_Livro acervo2(l2);
    Acervo_Livro acervo3(l3);
    Acervo_Livro acervo4(l4);
    Acervo_Livro acervo5(l5);
    Acervo_Livro acervo6(l6);
    Acervo_Livro acervo7(l7);
    Acervo_Livro acervo8(l8);
    Acervo_Livro acervo9(l9);
    
    SUBCASE("O usuário inserido é inválido: deve lançar uma exceção"){
        std::shared_ptr<Usuario> u1 = nullptr;
        REQUIRE_THROWS_AS(Gerenciador_Emprestimo::pegar_livro_emprestado(u1, l1, acervo1), std::invalid_argument);
        REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::pegar_livro_emprestado(u1, l1, acervo1), "Erro: Esse usuário não existe.");
    }
    SUBCASE("Testando quando o usuário tenta pegar um livro sem unidades disponíveis."){
        std::list<Livro> lista_reserva1 = a1->get_Lista_Livros_Usuario();

        CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l9, acervo9) == 0); 
    }
    SUBCASE("Testando quando usuário tenta pegar um livro emprestado, mas o usuário está penalizado."){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l1,acervo1);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);

        emprestimo->data_Emprestimo = std::chrono::system_clock::now() - std::chrono::hours(17*24);
        emprestimo->data_Devolucao = emprestimo->data_Emprestimo + std::chrono::hours(14*24);
        emprestimo->data_Devolucao_Real = std::chrono::system_clock::now();

        Gerenciador_Emprestimo::criar_penalizacao(*a1, *emprestimo);
        CHECK(emprestimo->usuario->is_penalizado());
        CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1) == -1);
    }
    SUBCASE("Testando a função com usuários com limite de 7 livros"){
        SUBCASE("Quando Usuario ainda não pegou o limite máximo de livros"){
            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a2));
            CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a2, l1, acervo1) > 0);
        }
        SUBCASE("Quando Usuário quer pegar um empréstimo, mas já pegou o limite máximo de livros: o empréstimo não será permitido."){
            int id1 = Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l1, acervo1);
            int id2 = Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l2, acervo2);
            int id3 = Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l3, acervo3);
            int id4 = Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l4, acervo4);
            int id5 = Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l5, acervo5);
            int id6 = Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l6, acervo6);
            int id7 = Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l7, acervo7);

            REQUIRE(id1 > 0);
            REQUIRE(id2 > 0);
            REQUIRE(id3 > 0);
            REQUIRE(id4 > 0);
            REQUIRE(id5 > 0);
            REQUIRE(id6 > 0);
            REQUIRE(id7 > 0);

            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a2) == false);
            CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a2, l8, acervo8) == -1);
        }     
    }
    SUBCASE("Testando a função usando usuários com limite de 5 livros."){
        SUBCASE("Quando Usuario ainda não pegou o limite máximo de livros."){
            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a1));
        }
        SUBCASE("Quando Aluno comum ou Funcionário da UFMG querem pegar um empréstimo e já pegaram o limite máximo de livros permitido"){
            int id1 = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l1, acervo1);
            int id2 = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l2, acervo2);
            int id3 = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l3, acervo3);
            int id4 = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l4, acervo4);
            int id5 = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l5, acervo5);

            REQUIRE(id1 > 0);
            REQUIRE(id2 > 0);
            REQUIRE(id3 > 0);
            REQUIRE(id4 > 0);
            REQUIRE(id5 > 0);

            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a1) == false);
            CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l6, acervo6) == -1);
        }
    }
}

TEST_CASE("Testando a função que renova empréstimo"){
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Acervo_Livro::LimparAcervo();

    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    std::shared_ptr<Usuario> u1 = nullptr;

    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Acervo_Livro acervo1(l1);

    SUBCASE("O empréstimo inserido é inválido: deve lançar uma exceção"){
        SUBCASE("O usuário de empréstimo é inválido"){
            Emprestimo emprestimo {};
            emprestimo.usuario = u1;
            emprestimo.livro = &l1;
            emprestimo.id_emprestimo = 102;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::renovar_emprestimo(emprestimo, acervo1), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::renovar_emprestimo(emprestimo, acervo1), "Erro: Esse empréstimo não é válido.");
        }
        SUBCASE("O livro de empréstimo é inválido"){
            Emprestimo emprestimo {};
            emprestimo.usuario = a1;
            emprestimo.livro = nullptr;
            emprestimo.id_emprestimo = 103;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::renovar_emprestimo(emprestimo, acervo1), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::renovar_emprestimo(emprestimo, acervo1), "Erro: Esse empréstimo não é válido.");
        }
        SUBCASE("O id de empréstimo é inválido"){
            Emprestimo emprestimo {};
            emprestimo.usuario = a1;
            emprestimo.livro = &l1;
            emprestimo.id_emprestimo = 0;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::renovar_emprestimo(emprestimo, acervo1), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::renovar_emprestimo(emprestimo, acervo1), "Erro: Esse empréstimo não é válido.");
        }
        SUBCASE("O empréstimo inserido não existe"){
            Emprestimo emprestimo {};
            emprestimo.usuario = a1;
            emprestimo.livro = &l1;
            emprestimo.id_emprestimo = 104;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::renovar_emprestimo(emprestimo, acervo1), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::renovar_emprestimo(emprestimo, acervo1), "Erro: Empréstimo não encontrado.");
        }
    }
    SUBCASE("Há o pedido de renovação de empréstimo e há unidades disponíveis do exemplar"){
        int id1 = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);
        REQUIRE(id1 > 0);

        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id1);
        REQUIRE(emprestimo != nullptr);

        int id2 = Gerenciador_Emprestimo::renovar_emprestimo(*emprestimo, acervo1);
        REQUIRE(id2 > 0);

        CHECK(id1 != id2);
    }
    SUBCASE("Há pedido de renovação de empréstimo, mas não há unidades disponíveis do exemplar: usuário deve entrar na lista de espera"){
        std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
        std::shared_ptr<Usuario> a2 = std::make_shared<Usuario> (10, "2026000001", "senha", "Maria");
        std::shared_ptr<Usuario> a3 = std::make_shared<Usuario> (11, "2026000001", "senha", "Clara");

        Livro l2("Titulo2", "Autor2", "Pais2", "Editora2", 2026, "CDD2", "ISBN2", 2);
        Acervo_Livro acervo2(l2);

        int id1 = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l2, acervo2);
        REQUIRE(id1 > 0);

        int id2 = Gerenciador_Emprestimo::pegar_livro_emprestado(a2, l2, acervo2);
        REQUIRE(id2 > 0);

        std::vector<std::shared_ptr<Usuario>> lista_usuarios1 = l2.get_lista_espera();

        Gerenciador_Emprestimo::entrar_lista_espera(a3, l2);

        std::list<Livro> lista_livros_reservados_a2_1 = a2->get_Lista_Livros_Usuario();

        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id2);
        REQUIRE(emprestimo != nullptr);

        int id3 = Gerenciador_Emprestimo::renovar_emprestimo(*emprestimo, acervo2);

        std::vector<std::shared_ptr<Usuario>> lista_usuarios2 = l2.get_lista_espera();

        std::list<Livro> lista_livros_reservados_a2_2 = a2->get_Lista_Livros_Usuario();

        CHECK(id3 == 0);
        CHECK(lista_usuarios1 < lista_usuarios2);
        CHECK(lista_livros_reservados_a2_1.size() > lista_livros_reservados_a2_2.size());
    }
}

TEST_CASE("Testando a função que penaliza um usuário"){
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Acervo_Livro::LimparAcervo();

    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    std::shared_ptr<Usuario> a2 = std::make_shared<Usuario> (10, "2026000001", "senha", "Maria");
    std::shared_ptr<Usuario> u1 = nullptr;

    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Acervo_Livro acervo1(l1);

    SUBCASE("Empréstimo inserido é inválido: deve lançar uma exceção"){
        SUBCASE("O usuário de empréstimo é inválido"){
            Emprestimo emprestimo {};
            emprestimo.usuario = u1;
            emprestimo.livro = &l1;
            emprestimo.id_emprestimo = 113;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::criar_penalizacao(*a1, emprestimo), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::criar_penalizacao(*a1,emprestimo), "Erro: Esse empréstimo não é válido.");
        }
        SUBCASE("O livro de empréstimo é inválido"){
            Emprestimo emprestimo {};
            emprestimo.usuario = a1;
            emprestimo.livro = nullptr;
            emprestimo.id_emprestimo = 114;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::criar_penalizacao(*a1, emprestimo), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::criar_penalizacao(*a1,emprestimo), "Erro: Esse empréstimo não é válido.");
        }
        SUBCASE("O id de empréstimo é inválido"){
            Emprestimo emprestimo {};
            emprestimo.usuario = a1;
            emprestimo.livro = &l1;
            emprestimo.id_emprestimo = 0;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::criar_penalizacao(*a1, emprestimo), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::criar_penalizacao(*a1,emprestimo), "Erro: Esse empréstimo não é válido.");
        }
    }
    SUBCASE("O empréstimo inserido não pertence ao usuário: deve lançar uma exceção"){
        Emprestimo emprestimo {};
        emprestimo.usuario = a2;
        emprestimo.livro = &l1;
        emprestimo.id_emprestimo = 115;
        REQUIRE_THROWS_AS(Gerenciador_Emprestimo::criar_penalizacao(*a1, emprestimo), std::invalid_argument);
        REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::criar_penalizacao(*a1,emprestimo), "Erro: Esse empréstimo não pertence a esse usuário.");

    }
    SUBCASE("Usuário é válido e o empréstimo pertence a ele"){ 
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l1,acervo1);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);

        emprestimo->data_Emprestimo = std::chrono::system_clock::now() - std::chrono::hours(17*24);
        emprestimo->data_Devolucao = emprestimo->data_Emprestimo + std::chrono::hours(14*24);
        emprestimo->data_Devolucao_Real = std::chrono::system_clock::now();

        Gerenciador_Emprestimo::criar_penalizacao(*a1, *emprestimo);
        CHECK(a1->is_penalizado());
    }
}

TEST_CASE("Testando a função que chama o próximo empréstimo de um determinado livro que acaba de ser devolvido"){
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Acervo_Livro::LimparAcervo();
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    std::shared_ptr<Usuario> a2 = std::make_shared<Usuario> (10, "2026000001", "senha", "Maria");

    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 1);
    Acervo_Livro acervo1(l1);

    SUBCASE("É chamado um novo empréstimo, porém a lista de espera está vazia"){
        Emprestimo emprestimo;
        emprestimo.usuario = a1;
        emprestimo.livro = &l1;
        emprestimo.id_emprestimo = 105;
        CHECK(Gerenciador_Emprestimo::chamar_proximo_emprestimo(emprestimo, acervo1) == -1);
    }
    SUBCASE("É chamado um novo empréstimo, após a devolução de uma unidade do livro (logo, esse exemplar deve ser disponibilizado para o próximo usuário da lista"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);
        Emprestimo* emp1 = Gerenciador_Emprestimo::buscar_emprestimo(id);
        
        std::list<Livro> livros1 = a2->get_Lista_Livros_Usuario();

        Gerenciador_Emprestimo::entrar_lista_espera(a2, l1);

        Gerenciador_Emprestimo::devolver_emprestimo(*emp1, acervo1);
        
        std::list<Livro> livros2 = a2->get_Lista_Livros_Usuario();
        
        CHECK(livros1.size() < livros2.size());
    }
}

TEST_CASE("Testando a função que retorna o status de um empréstimo"){
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Acervo_Livro::LimparAcervo();

    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    std::shared_ptr<Usuario> u1 = nullptr;

    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Acervo_Livro acervo1(l1);

    SUBCASE("O empréstimo inserido possui parâmetros inválidos: deve lançar uma exceção"){
        SUBCASE("O usuário de empréstimo é inválido"){
            Emprestimo emprestimo1 {};
            emprestimo1.usuario = u1;
            emprestimo1.livro = &l1;
            emprestimo1.id_emprestimo = 106;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::status_emprestimo(emprestimo1), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::status_emprestimo(emprestimo1), "Erro: Esse empréstimo não é válido.");
        }
        SUBCASE("O livro de empréstimo é inválido"){
            Emprestimo emprestimo2 {};
            emprestimo2.usuario = a1;
            emprestimo2.livro = nullptr;
            emprestimo2.id_emprestimo = 111;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::status_emprestimo(emprestimo2), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::status_emprestimo(emprestimo2), "Erro: Esse empréstimo não é válido.");
        }
        SUBCASE("O id de empréstimo é inválido"){
            Emprestimo emprestimo3 {};
            emprestimo3.usuario = a1;
            emprestimo3.livro = &l1;
            emprestimo3.id_emprestimo = 0;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::status_emprestimo(emprestimo3), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::status_emprestimo(emprestimo3), "Erro: Esse empréstimo não é válido.");
        }
    }
    SUBCASE("O empréstimo inserido não existe: deve lançar uma exceção"){
        Emprestimo emprestimo4 {};
        emprestimo4.usuario = a1;
        emprestimo4.livro = &l1;
        emprestimo4.id_emprestimo = 112;

        REQUIRE_THROWS_AS(Gerenciador_Emprestimo::status_emprestimo(emprestimo4), std::invalid_argument);
        REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::status_emprestimo(emprestimo4), "Erro: Empréstimo não encontrado.");
    }
    SUBCASE("Empréstimo em andamento: retorna verdadeiro"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);

        CHECK(Gerenciador_Emprestimo::status_emprestimo(*emprestimo));
    }
    SUBCASE("Empréstimo finalizado: retorna falso"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);

        Gerenciador_Emprestimo::devolver_emprestimo(*emprestimo, acervo1);

        CHECK(Gerenciador_Emprestimo::status_emprestimo(*emprestimo) == false);
    }
}

TEST_CASE("Testando função que implementa a devolução de um empréstimo"){
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Acervo_Livro::LimparAcervo();

    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    std::shared_ptr<Usuario> u1 = nullptr;

    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Acervo_Livro acervo1(l1);

    SUBCASE("O empréstimo inserido possui parâmetros inválidos: deve lançar exceções."){
            SUBCASE("Usuário de empréstimo é inválido: deve lançar uma exceção"){
                Emprestimo emprestimo {};
                emprestimo.usuario = u1;
                emprestimo.livro = &l1;
                emprestimo.id_emprestimo = 107;
                REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::devolver_emprestimo(emprestimo, acervo1), "Erro: Esse empréstimo não é válido.");
                REQUIRE_THROWS_AS(Gerenciador_Emprestimo::devolver_emprestimo(emprestimo, acervo1), std::invalid_argument);
            }
            SUBCASE("O livro de empréstimo é inválido: deve lançar uma exceção."){
                Emprestimo emprestimo {};
                emprestimo.usuario = a1;
                emprestimo.livro = nullptr;
                emprestimo.id_emprestimo = 108;
                REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::devolver_emprestimo(emprestimo, acervo1), "Erro: Esse empréstimo não é válido.");
                REQUIRE_THROWS_AS(Gerenciador_Emprestimo::devolver_emprestimo(emprestimo, acervo1), std::invalid_argument);
            }
            SUBCASE("O id de empréstimo é inválido: deve lançar uma exceção."){
                Emprestimo emprestimo {};
                emprestimo.usuario = a1;
                emprestimo.livro = &l1;
                emprestimo.id_emprestimo = 0;
                REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::devolver_emprestimo(emprestimo, acervo1), "Erro: Esse empréstimo não é válido.");
                REQUIRE_THROWS_AS(Gerenciador_Emprestimo::devolver_emprestimo(emprestimo, acervo1), std::invalid_argument);
            }
    }
    SUBCASE("O empréstimo inserido não existe: deve lançar uma exceção."){
        Emprestimo emprestimo {};
        emprestimo.usuario = a1;
        emprestimo.livro = &l1;
        emprestimo.id_emprestimo = 109;
        REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::devolver_emprestimo(emprestimo, acervo1), "Erro: Empréstimo não encontrado.");
        REQUIRE_THROWS_AS(Gerenciador_Emprestimo::devolver_emprestimo(emprestimo, acervo1), std::invalid_argument);
    }
    SUBCASE("O empréstimo devolvido está inativado"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);
        emprestimo->ativo = false;

        CHECK(Gerenciador_Emprestimo::status_emprestimo(*emprestimo) == false);
        CHECK(Gerenciador_Emprestimo::devolver_emprestimo(*emprestimo, acervo1) == false);
    }
    SUBCASE("O empréstimo devolvido está regularizado"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);

        CHECK(Gerenciador_Emprestimo::status_emprestimo(*emprestimo));
        CHECK(Gerenciador_Emprestimo::devolver_emprestimo(*emprestimo, acervo1));

        CHECK(Gerenciador_Emprestimo::status_emprestimo(*emprestimo) == false);
        CHECK(Gerenciador_Emprestimo::checar_atraso(*emprestimo) == false);
        CHECK(emprestimo->usuario->is_penalizado() == false);
        
    }
    SUBCASE("O empréstimo devolvido está atrasado: a função deve penalizar o usuário"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);
        emprestimo->data_Emprestimo = std::chrono::system_clock::now() - std::chrono::hours(10*24);
        emprestimo->data_Devolucao = std::chrono::system_clock::now() - std::chrono::hours(3*24);

        CHECK(Gerenciador_Emprestimo::devolver_emprestimo(*emprestimo, acervo1) == true);
        CHECK(Gerenciador_Emprestimo::status_emprestimo(*emprestimo) == false);
        CHECK(Gerenciador_Emprestimo::checar_atraso(*emprestimo) == true);
        CHECK(emprestimo->usuario->is_penalizado() == true);
    }
}

TEST_CASE("Testando função que insere o usuário na lista de espera"){
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Acervo_Livro::LimparAcervo();
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    std::shared_ptr<Usuario> u1 = nullptr;
    Livro l1("Titulo2", "Autor2", "Pais2", "Editora2", 2026, "CDD2", "ISBN2", 7);
    Acervo_Livro acervo1 (l1);

    SUBCASE("Usuário é inexistente: deve ser lançada uma exceção"){
        REQUIRE_THROWS_AS(Gerenciador_Emprestimo::entrar_lista_espera(u1,l1), std::invalid_argument);
        REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::entrar_lista_espera(u1,l1), "Erro: Esse usuário não existe.");     
    }
    SUBCASE("Usuário deseja entrar na lista de espera, porém o usuário está penalizado"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l1,acervo1);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);

        emprestimo->data_Emprestimo = std::chrono::system_clock::now() - std::chrono::hours(17*24);
        emprestimo->data_Devolucao = emprestimo->data_Emprestimo + std::chrono::hours(14*24);
        emprestimo->data_Devolucao_Real = std::chrono::system_clock::now();

        Gerenciador_Emprestimo::criar_penalizacao(*a1, *emprestimo);

        std::vector<std::shared_ptr<Usuario>> lista1 = l1.get_lista_espera();

        Gerenciador_Emprestimo::entrar_lista_espera(a1, l1);

        std::vector<std::shared_ptr<Usuario>> lista2 = l1.get_lista_espera();

        CHECK(lista1.size() == lista2.size());
    }
    SUBCASE("Usuário deseja entrar na lista de espera e ele está regularizado"){
        std::vector<std::shared_ptr<Usuario>> lista1 = l1.get_lista_espera(); 

        Gerenciador_Emprestimo::entrar_lista_espera(a1, l1);

        std::vector<std::shared_ptr<Usuario>> lista2 = l1.get_lista_espera();
        CHECK(lista1.size() < lista2.size());
    }
}

TEST_CASE("Testando função que retira o usuário da lista de espera"){
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    std::shared_ptr<Usuario> u1 = nullptr;
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    
    SUBCASE("O usuário inserido não é válido"){
        REQUIRE_THROWS_AS(Gerenciador_Emprestimo::sair_lista_espera(u1,l1), std::invalid_argument);
        REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::sair_lista_espera(u1,l1), "Erro: Esse usuário não existe.");
    }
    SUBCASE("O usuário inserido está na lista de espera do livro"){
        Gerenciador_Emprestimo::entrar_lista_espera(a1,l1);
        std::vector<std::shared_ptr<Usuario>> lista1 = l1.get_lista_espera();

        Gerenciador_Emprestimo::sair_lista_espera(a1,l1);
        std::vector<std::shared_ptr<Usuario>> lista2 = l1.get_lista_espera();

        CHECK(lista1.size() > lista2.size());
    }
    SUBCASE("O usuário inserido não está na lista de espera do livro"){
        std::vector<std::shared_ptr<Usuario>> lista1 = l1.get_lista_espera();

        Gerenciador_Emprestimo::sair_lista_espera(a1,l1);

        std::vector<std::shared_ptr<Usuario>> lista2 = l1.get_lista_espera();
        
        CHECK(lista1.size() == lista2.size());
    }
}

TEST_CASE("Testando a função que checa o estado da lista de espera do livro"){
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 1);
    SUBCASE("A lista de espera está vazia: retorna verdadeiro"){
        CHECK(Gerenciador_Emprestimo::lista_espera_livro_livre(l1) == true);
    }
    SUBCASE("A lista de espera está ocupada: retorna falso"){
        l1.adicionar_usuario_lista_espera(a1);
        CHECK(Gerenciador_Emprestimo::lista_espera_livro_livre(l1) == false);
    }
}

TEST_CASE("Testando a função que checa o estoque de determinado livro"){
    Acervo_Livro::LimparAcervo();
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 0);
    Livro l2("Titulo2", "Autor2", "Pais2", "Editora2", 2026, "CDD2", "ISBN2", 7);
        Acervo_Livro acervo1(l1);
    Acervo_Livro acervo2(l2);
    SUBCASE("Há exemplares disponíveis para empréstimo"){
        CHECK(Gerenciador_Emprestimo::estoque_contem_livro(acervo2, l2.get_ISBN()));
    }
    SUBCASE("Não há exemplares disponíveis para empréstimo"){
        CHECK(Gerenciador_Emprestimo::estoque_contem_livro(acervo1, l1.get_ISBN()) == false);
    }
}

TEST_CASE("Testando a função que checa o atraso de um empréstimo."){
    Acervo_Livro::LimparAcervo();
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Acervo_Livro acervo(l1);
    std::shared_ptr<Usuario> u1 = nullptr;
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    SUBCASE("O empréstimo inserido possui parâmetros inválidos: deve lançar uma exceção."){
        SUBCASE("O usuário de empréstimo é inválido."){
            Emprestimo emprestimo1 {};
            emprestimo1.usuario = u1;
            emprestimo1.livro = &l1;
            emprestimo1.id_emprestimo = 117;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::checar_atraso(emprestimo1), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::checar_atraso(emprestimo1), "Erro: Esse empréstimo não é válido.");
        }
        SUBCASE("O livro de empréstimo é inválido."){
            Emprestimo emprestimo2 {};
            emprestimo2.usuario = a1;
            emprestimo2.livro = nullptr;
            emprestimo2.id_emprestimo = 118;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::checar_atraso(emprestimo2), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::checar_atraso(emprestimo2), "Erro: Esse empréstimo não é válido.");
        }
        SUBCASE("O id de empréstimo é inválido."){
            Emprestimo emprestimo3 {};
            emprestimo3.usuario = a1;
            emprestimo3.livro = &l1;
            emprestimo3.id_emprestimo = 0;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::checar_atraso(emprestimo3), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::checar_atraso(emprestimo3), "Erro: Esse empréstimo não é válido.");
        }
    }
    SUBCASE("O empréstimo inserido não existe: deve lançar uma exceção"){
        Emprestimo emprestimo4 {};
        emprestimo4.usuario = a1;
        emprestimo4.livro = &l1;
        emprestimo4.id_emprestimo = 119;

        REQUIRE_THROWS_AS(Gerenciador_Emprestimo::checar_atraso(emprestimo4), std::invalid_argument);
        REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::checar_atraso(emprestimo4), "Erro: Empréstimo não encontrado.");
    }
    SUBCASE("O empréstimo não está atrasado."){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l1,acervo);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);

        CHECK(Gerenciador_Emprestimo::devolver_emprestimo(*emprestimo, acervo));
        CHECK(Gerenciador_Emprestimo::checar_atraso(*emprestimo) == false);
    }
    SUBCASE("O empréstimo está atrasado."){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l1,acervo);
        Emprestimo* emprestimo2 = Gerenciador_Emprestimo::buscar_emprestimo(id);

        emprestimo2->data_Devolucao = std::chrono::system_clock::now() - std::chrono::hours(3*24);
        emprestimo2->data_Emprestimo = emprestimo2->data_Devolucao - std::chrono::hours(14*24);
        emprestimo2->data_Devolucao_Real = std::chrono::system_clock::now();

        CHECK(Gerenciador_Emprestimo::devolver_emprestimo(*emprestimo2, acervo));
        CHECK(Gerenciador_Emprestimo::checar_atraso(*emprestimo2));
    }
}

TEST_CASE("Testando função que solicita a devolução"){
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Acervo_Livro::LimparAcervo();

    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Acervo_Livro acervo(l1);

    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    SUBCASE("Empréstimo não existe: deve retornar falso"){
        CHECK(Gerenciador_Emprestimo::solicitar_devolucao(100000) == false);
    }
    SUBCASE("O empréstimo estava inativo: deve retornar falso"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l1,acervo);
        REQUIRE(id > 0);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);
        Gerenciador_Emprestimo::devolver_emprestimo(*emprestimo, acervo);
        
        CHECK(Gerenciador_Emprestimo::solicitar_devolucao(emprestimo->id_emprestimo) == false);
    }
    SUBCASE("A devolução do empréstimo já foi solicitada: deve retornar falso"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l1,acervo);
        REQUIRE(id > 0);
        Gerenciador_Emprestimo::solicitar_devolucao(id);
        CHECK(Gerenciador_Emprestimo::solicitar_devolucao(id) == false);

    }
    SUBCASE("O empréstimo cumpre todos os requisitos: deve retornar verdadeiro"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l1,acervo);
        REQUIRE(id > 0);
        CHECK(Gerenciador_Emprestimo::solicitar_devolucao(id));
    }
}

TEST_CASE("Testando a função que penaliza usuário por danificar livro"){
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Acervo_Livro::LimparAcervo();

    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    std::shared_ptr<Usuario> a2 = std::make_shared<Usuario> (10, "2026000001", "senha", "Maria");
    std::shared_ptr<Usuario> u1 = nullptr;

    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Acervo_Livro acervo1(l1);

    SUBCASE("Empréstimo inserido é inválido: deve lançar uma exceção"){
        SUBCASE("O usuário de empréstimo é inválido"){
            Emprestimo emprestimo {};
            emprestimo.usuario = u1;
            emprestimo.livro = &l1;
            emprestimo.id_emprestimo = 113;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::criar_penalizacao(*a1, emprestimo), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::criar_penalizacao(*a1,emprestimo), "Erro: Esse empréstimo não é válido.");
        }
        SUBCASE("O livro de empréstimo é inválido"){
            Emprestimo emprestimo {};
            emprestimo.usuario = a1;
            emprestimo.livro = nullptr;
            emprestimo.id_emprestimo = 114;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::criar_penalizacao(*a1, emprestimo), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::criar_penalizacao(*a1,emprestimo), "Erro: Esse empréstimo não é válido.");
        }
        SUBCASE("O id de empréstimo é inválido"){
            Emprestimo emprestimo {};
            emprestimo.usuario = a1;
            emprestimo.livro = &l1;
            emprestimo.id_emprestimo = 0;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::criar_penalizacao(*a1, emprestimo), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::criar_penalizacao(*a1,emprestimo), "Erro: Esse empréstimo não é válido.");
        }
    }
    SUBCASE("O empréstimo inserido não pertence ao usuário: deve lançar uma exceção"){
        Emprestimo emprestimo {};
        emprestimo.usuario = a2;
        emprestimo.livro = &l1;
        emprestimo.id_emprestimo = 115;
        REQUIRE_THROWS_AS(Gerenciador_Emprestimo::criar_penalizacao(*a1, emprestimo), std::invalid_argument);
        REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::criar_penalizacao(*a1,emprestimo), "Erro: Esse empréstimo não pertence a esse usuário.");

    }
    SUBCASE("Se o livro está amassado"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);
        emprestimo->livro_danificado = true;
        std::string estado = "Amassado";
        std::chrono::system_clock::time_point hoje = std::chrono::system_clock::now();
        Gerenciador_Emprestimo::penalizar_livro_danificado(*a1, *emprestimo, estado);
        CHECK(a1->is_penalizado());
        CHECK(a1->get_data_penalizacao_fim() >= hoje + std::chrono::hours(4*24));

    }
    SUBCASE("Se o livro está molhado"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);
        emprestimo->livro_danificado = true;
        std::string estado = "Molhado";
        std::chrono::system_clock::time_point hoje = std::chrono::system_clock::now();
        Gerenciador_Emprestimo::penalizar_livro_danificado(*a1, *emprestimo, estado);
        CHECK(a1->is_penalizado());
        CHECK(a1->get_data_penalizacao_fim() >= hoje + std::chrono::hours(6*24));
    }
    SUBCASE("Se o livro está com páginas faltando"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);
        emprestimo->livro_danificado = true;
        std::string estado = "Paginas faltando";
        std::chrono::system_clock::time_point hoje = std::chrono::system_clock::now();
        Gerenciador_Emprestimo::penalizar_livro_danificado(*a1, *emprestimo, estado);
        CHECK(a1->is_penalizado());
        CHECK(a1->get_data_penalizacao_fim() >= hoje + std::chrono::hours(8*24));
    }
    SUBCASE("Se o livro está inutilizável: o usuário não é penalizado pois seu perfil é apagado do sistema"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);
        emprestimo->livro_danificado = true;
        std::string estado = "Inutilizavel";
        Gerenciador_Emprestimo::penalizar_livro_danificado(*a1, *emprestimo, estado);
        CHECK(a1->is_penalizado() == false);
    }
}

TEST_CASE("Testando a função que armazena as reservas do usuário"){
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Acervo_Livro::LimparAcervo();

    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Acervo_Livro acervo(l1);
    SUBCASE("É inserido um login que não existe no map de reservas"){
        std::vector<std::string> lista = Gerenciador_Emprestimo::reservas_do_usuario(a1->get_login());
        CHECK(lista.empty());
    }
    SUBCASE("É inserido um login que existe no map de reservas"){
        std::shared_ptr<Usuario> a2 = std::make_shared<Usuario> (10, "2026000001", "senha", "Maria");
        Gerenciador_Emprestimo::entrar_lista_espera(a2,l1);
        std::vector<std::string> lista = Gerenciador_Emprestimo::reservas_do_usuario(a2->get_login());
        CHECK(static_cast<int>(lista.size()) == 1);
    }
}

TEST_CASE("Testando a função que armazena os empréstimos do usuário"){
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Acervo_Livro::LimparAcervo();
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Acervo_Livro acervo(l1);

    SUBCASE("É inserido um usuário que não possui empréstimos"){
        CHECK(Gerenciador_Emprestimo::emprestimos_do_usuario(a1->get_login()).empty());
    }
    SUBCASE("É inserido o login de um usuário que possui empréstimos no sistema"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l1,acervo);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);
        std::vector<Emprestimo> lista = Gerenciador_Emprestimo::emprestimos_do_usuario(emprestimo->usuario->get_login());
        CHECK(static_cast<int>(lista.size()) == 1);
    }
}

TEST_CASE("Testando a função que armazena as reservas do usuário"){
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Acervo_Livro::LimparAcervo();
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Acervo_Livro acervo(l1);
    SUBCASE("O usuário não realizou nenhuma reserva: o vetor deve retornar vazio"){
        std::vector<std::string> lista_reservas = Gerenciador_Emprestimo::reservas_do_usuario(a1->get_login());
        CHECK(lista_reservas.empty());
    }
    SUBCASE("O usuario realizou uma reserva, a função deve retornar o vetor que a armazena"){
        Gerenciador_Emprestimo::entrar_lista_espera(a1,l1);
        std::vector<std::string> lista_reservas = Gerenciador_Emprestimo::reservas_do_usuario(a1->get_login());
        CHECK(static_cast<int>(lista_reservas.size()) == 1);
    }
}

TEST_CASE("Testando a função que penaliza usuário por danificar livro"){
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Acervo_Livro acervo(l1);
    std::shared_ptr<Usuario> u1 = nullptr;
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    std::shared_ptr<Usuario> a2 = std::make_shared<Usuario> (10, "2026000001", "senha", "Maria");
    
    SUBCASE("Empréstimo inserido é inválido: deve lançar uma exceção"){
        SUBCASE("O usuário de empréstimo é inválido"){
            Emprestimo emprestimo {};
            emprestimo.usuario = u1;
            emprestimo.livro = &l1;
            emprestimo.id_emprestimo = 113;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::penalizar_livro_danificado(*a1, emprestimo, "Amassado"), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::penalizar_livro_danificado(*a1,emprestimo, "Amassado"), "Erro: Esse empréstimo não é válido.");
        }
        SUBCASE("O livro de empréstimo é inválido"){
            Emprestimo emprestimo {};
            emprestimo.usuario = a1;
            emprestimo.livro = nullptr;
            emprestimo.id_emprestimo = 114;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::penalizar_livro_danificado(*a1, emprestimo, "Amassado"), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::penalizar_livro_danificado(*a1,emprestimo, "Amassado"), "Erro: Esse empréstimo não é válido.");
        }
        SUBCASE("O id de empréstimo é inválido"){
            Emprestimo emprestimo {};
            emprestimo.usuario = a1;
            emprestimo.livro = &l1;
            emprestimo.id_emprestimo = 0;

            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::penalizar_livro_danificado(*a1, emprestimo, "Amassado"), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::penalizar_livro_danificado(*a1,emprestimo, "Amassado"), "Erro: Esse empréstimo não é válido.");
        }
    }
    SUBCASE("O usuário inserido não pertence a esse empréstimo: deve lançar uma exceção"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);
        
        CHECK(Gerenciador_Emprestimo::devolver_emprestimo(*emprestimo, acervo));
        REQUIRE_THROWS_AS(Gerenciador_Emprestimo::penalizar_livro_danificado(*a2, *emprestimo, "Amassado"), std::invalid_argument);
        REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::penalizar_livro_danificado(*a2, *emprestimo, "Amassado"), "Erro: Esse empréstimo não pertence a esse usuário.");
    }
    SUBCASE("O Bibliotecario insere que o livro está amassado"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);
        emprestimo->livro_danificado = true;
        CHECK(Gerenciador_Emprestimo::devolver_emprestimo(*emprestimo, acervo));
        std::chrono::system_clock::time_point hoje = std::chrono::system_clock::now();
        Gerenciador_Emprestimo::penalizar_livro_danificado(*a1, *emprestimo, "Amassado");
        CHECK(a1->is_penalizado());
        CHECK(a1->get_data_penalizacao_fim() >= hoje + std::chrono::hours(4*24)); 
    }
    SUBCASE("O Bibliotecário insere que o livro está molhado"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);
        emprestimo->livro_danificado = true;
        CHECK(Gerenciador_Emprestimo::devolver_emprestimo(*emprestimo, acervo));
        std::chrono::system_clock::time_point hoje = std::chrono::system_clock::now();
        Gerenciador_Emprestimo::penalizar_livro_danificado(*a1, *emprestimo, "Molhado");
        CHECK(a1->is_penalizado());
        CHECK(a1->get_data_penalizacao_fim() >= hoje + std::chrono::hours(6*24));        
    }
    SUBCASE("O Bibliotecario insere que o livro está com páginas faltando"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);
        emprestimo->livro_danificado = true;
        CHECK(Gerenciador_Emprestimo::devolver_emprestimo(*emprestimo, acervo));
        std::chrono::system_clock::time_point hoje = std::chrono::system_clock::now();
        Gerenciador_Emprestimo::penalizar_livro_danificado(*a1, *emprestimo, "Paginas faltando");
        CHECK(a1->is_penalizado());
        CHECK(a1->get_data_penalizacao_fim() >= hoje + std::chrono::hours(8*24));        
    }
    SUBCASE("O Bibliotecario insere que o livro está inutilizável"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);
        emprestimo->livro_danificado = true;    
        CHECK(Gerenciador_Emprestimo::devolver_emprestimo(*emprestimo, acervo));
        Gerenciador_Emprestimo::penalizar_livro_danificado(*a1, *emprestimo, "Inutilizavel");
        CHECK(a1->is_penalizado() == false);
        bool sem_penalizacao = (a1->get_data_penalizacao_fim() == std::chrono::system_clock::time_point{});
        CHECK(a1->get_data_penalizacao_fim() == std::chrono::system_clock::time_point{});  
        CHECK(sem_penalizacao);      
    }
}
TEST_CASE("Testando a função que calcula a data de devolução de um empréstimo"){
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Acervo_Livro acervo(l1);
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    std::shared_ptr<Usuario> a2 = std::make_shared<Usuario> (10, "2026000001", "senha", "Maria");
    
    SUBCASE("Usuário com id 11 ou 14 (14 dias)"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);
        Gerenciador_Emprestimo::calcular_data_devolucao(*emprestimo);
        bool duracao = (emprestimo->data_Devolucao - emprestimo->data_Emprestimo == std::chrono::hours(24*14));
        CHECK(duracao);
    }
    SUBCASE("Usuário com id 10, 12 ou 13 (28 dias)"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a2, l1, acervo);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);
        Gerenciador_Emprestimo::calcular_data_devolucao(*emprestimo);
        bool duracao = (emprestimo->data_Devolucao - emprestimo->data_Emprestimo == std::chrono::hours(24*28));
        CHECK(duracao);
    }
}

TEST_CASE("Testando a função que retorna a quantidade de empréstimos ativos de usuário"){
    Gerenciador_Emprestimo::limpar_dados_emprestimos();
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Acervo_Livro acervo(l1);
    std::shared_ptr<Usuario> u1 = nullptr;
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    std::shared_ptr<Usuario> a2 = std::make_shared<Usuario> (10, "2026000001", "senha", "Maria");
    SUBCASE("O usuário realiza um empréstimo e depois o devolve"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);

        CHECK(Gerenciador_Emprestimo::emprestimos_ativos_usuario(a1->get_login()) == 1);
        CHECK(Gerenciador_Emprestimo::devolver_emprestimo(*emprestimo, acervo));
        CHECK(Gerenciador_Emprestimo::emprestimos_ativos_usuario(a1->get_login()) == 0);
    }
}
#endif