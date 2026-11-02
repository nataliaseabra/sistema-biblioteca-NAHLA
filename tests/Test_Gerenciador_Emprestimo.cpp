#ifndef TEST_EMPRESTIMO_H
#define TEST_EMPRESTIMO_H

#include <map>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include "doctest.h"
#include "Bibliotecario.hpp"
#include "Acervo_Livro.hpp"
#include "Professor.hpp"
#include "Livro.hpp"
#include "Usuario.hpp"
#include "Gerenciador_Emprestimo.hpp"

TEST_CASE("Testando função que permite o empréstimo para usuário penalizado ou não") {
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario>(11, "2026000001", "senha", "Joao");
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);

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
        Emprestimo emprestimo;
        emprestimo.usuario = a1;
        emprestimo.livro = &l1;
        Gerenciador_Emprestimo::criar_penalizacao(*a1, emprestimo);
        CHECK(a1->is_penalizado() == true);
        CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a1) == false);
    }
}

TEST_CASE("Testando função que realiza o ato de pegar o empréstimo para o usuário") {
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
    
    SUBCASE("O usuário inserido é inválido: deve lançar uma exceção"){
        std::shared_ptr<Usuario> u1 = nullptr;
        Acervo_Livro acervo1(l1);
        REQUIRE_THROWS_AS(Gerenciador_Emprestimo::pegar_livro_emprestado(u1, l1, acervo1), std::invalid_argument);
        REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::pegar_livro_emprestado(u1, l1, acervo1), "Erro: Esse usuário não existe.");
    }
    SUBCASE("Testando quando o usuário tenta pegar um livro sem unidades disponíveis"){
        Acervo_Livro acervo9(l9);
        CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l9, acervo9) == 0); 
    }
    SUBCASE("Testando quando usuário tenta pegar um livro emprestado, mas o usuário está penalizado"){
        Emprestimo emprestimo;
        Acervo_Livro acervo1(l1);
        Gerenciador_Emprestimo::criar_penalizacao(*a1, emprestimo);
        CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1) == -1);
    }
    SUBCASE("Testando a função com usuários com limite de 7 livros"){
        SUBCASE("Quando Usuario ainda não pegou o limite máximo de livros"){
            Acervo_Livro acervo1(l1);
            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a2) == true);
            CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a2, l1, acervo1) != 0);
            CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a2, l1, acervo1) != -1);
            
        }
        SUBCASE("Quando Usuário quer pegar um empréstimo, mas já pegou o limite máximo de livros: o empréstimo não será permitido e pegar empréstimo também não"){
            Acervo_Livro acervo1(l1);
            Acervo_Livro acervo2(l2);
            Acervo_Livro acervo3(l3);
            Acervo_Livro acervo4(l4);
            Acervo_Livro acervo5(l5);
            Acervo_Livro acervo6(l6);
            Acervo_Livro acervo7(l7);
            Acervo_Livro acervo8(l8);

            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l1, acervo1);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l2, acervo2);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l3, acervo3);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l4, acervo4);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l5, acervo5);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l6, acervo6);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l7, acervo7);
            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a2) == false);
            CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a2, l8, acervo8) == -1);
        }     
    }
    SUBCASE("Testando a função com usuários com limite de 5 livros"){
        SUBCASE("Quando Usuario ainda não pegou o limite máximo de livros"){
            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a1) == true);
        }
        SUBCASE("Quando Aluno comum e Funcionário da UFMG querem pegar um empréstimo e já pegaram o limite máximo de livros permitido"){
            Acervo_Livro acervo1(l1);
            Acervo_Livro acervo2(l2);
            Acervo_Livro acervo3(l3);
            Acervo_Livro acervo4(l4);
            Acervo_Livro acervo5(l5);
            Acervo_Livro acervo6(l6);

            Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l1, acervo1);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l2, acervo2);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l3, acervo3);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l4, acervo4);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a1,l5, acervo5);
            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a1) == false);
            CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l6, acervo6) == -1);
        }
    }
}

TEST_CASE("Testando a função que renova empréstimo"){
    // SUBCASE("O empréstimo inserido é inválido: deve lançar uma exceção"){
    //     Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    //     Acervo_Livro acervo(l1);

    //     Emprestimo emprestimo {};
    //     REQUIRE_THROWS_AS(Gerenciador_Emprestimo::renovar_emprestimo(emprestimo, acervo), std::invalid_argument);
    //     REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::renovar_emprestimo(emprestimo, acervo), "Erro: Esse empréstimo não existe.");

    // }
    SUBCASE("Há o pedido de renovação de empréstimo e há unidades disponíveis do exemplar"){
        std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
        Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);

        Acervo_Livro acervo1(l1);

        int id1 = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);
        CHECK(id1 > 0);

        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id1);
        REQUIRE(emprestimo != nullptr);

        int id2 = Gerenciador_Emprestimo::renovar_emprestimo(*emprestimo, acervo1);
        CHECK(id2 > 0);

        CHECK(id1 != id2);
    }
    SUBCASE("Há pedido de renovação de empréstimo, mas não há unidades disponíveis do exemplar"){
        std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (10, "2026000001", "senha", "Maria");
        std::shared_ptr<Usuario> a2 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
        std::shared_ptr<Usuario> a3 = std::make_shared<Usuario> (11, "2026000001", "senha", "Clara");
        Livro l2("Titulo2", "Autor2", "Pais2", "Editora2", 2026, "CDD2", "ISBN2", 2);

        Acervo_Livro acervo2(l2);

        int id1 = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l2, acervo2);
        CHECK(id1 > 0);

        int id2 = Gerenciador_Emprestimo::pegar_livro_emprestado(a2, l2, acervo2);
        CHECK(id2 > 0);

        Gerenciador_Emprestimo::entrar_lista_espera(a3, l2);

        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id1);
        REQUIRE(emprestimo != nullptr);

        int id3 = Gerenciador_Emprestimo::renovar_emprestimo(*emprestimo, acervo2);
        CHECK(id3 == 0);
    }
}

TEST_CASE("Testando a função que penaliza um usuário"){
    // SUBCASE("Usuário e empréstimo inseridos são inválidos: deve lançar exceções"){
    //     SUBCASE("Usuário inválido"){
    //         std::shared_ptr<Usuario> u1 = nullptr;
    //         Emprestimo emprestimo;
    //         REQUIRE_THROWS_AS(Gerenciador_Emprestimo::criar_penalizacao(*u1, emprestimo), std::invalid_argument);
    //         REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::criar_penalizacao(*u1, emprestimo), "Erro: Esse usuário não existe.");
    //     }
    // }
    SUBCASE("Usuário é válido"){ 
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    Emprestimo emprestimo;
    Gerenciador_Emprestimo::criar_penalizacao(*a1, emprestimo);
    CHECK(a1->is_penalizado() == true);
    }
}

TEST_CASE("Testando a função que chama o próximo empréstimo de um determinado livro que acaba de ser devolvido"){
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    std::shared_ptr<Usuario> a2 = std::make_shared<Usuario> (10, "2026000001", "senha", "Maria");
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 1);

    SUBCASE("É chamado um novo empréstimo, porém a lista de espera está vazia"){
        Acervo_Livro acervo(l1);
        Emprestimo emprestimo;
        emprestimo.usuario = a1;
        emprestimo.livro = &l1;
        CHECK(Gerenciador_Emprestimo::chamar_proximo_emprestimo(emprestimo, acervo) == -1);
    }
    SUBCASE("É chamado um novo empréstimo, após a devolução de uma unidade do livro (logo, esse exemplar deve ser disponibilizado para o próximo usuário da lista"){
        Acervo_Livro acervo1(l1);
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
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Acervo_Livro acervo1(l1);
    Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);

    int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);
    Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);

    SUBCASE("Empréstimo em andamento: retorna verdadeiro"){
        CHECK(Gerenciador_Emprestimo::status_emprestimo(*emprestimo) == true);
    }
    SUBCASE("Empréstimo finalizado: retorna falso"){
        Gerenciador_Emprestimo::devolver_emprestimo(*emprestimo, acervo1);
        CHECK(Gerenciador_Emprestimo::status_emprestimo(*emprestimo) == false);
    }
}

TEST_CASE("Testando função que implementa a devolução de um empréstimo"){
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Acervo_Livro acervo1(l1);

    SUBCASE("O empréstimo devolvido está inativado"){
        Emprestimo emprestimo;
        emprestimo.usuario = a1;
        emprestimo.livro = &l1;
        emprestimo.ativo = false;
        CHECK(Gerenciador_Emprestimo::status_emprestimo(emprestimo) == false);
        CHECK(Gerenciador_Emprestimo::devolver_emprestimo(emprestimo, acervo1) == false);
    }
    SUBCASE("O empréstimo devolvido está regularizado"){
        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1, acervo1);
        Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id);

        CHECK(Gerenciador_Emprestimo::devolver_emprestimo(*emprestimo, acervo1) == true);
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
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    Livro l1("Titulo2", "Autor2", "Pais2", "Editora2", 2026, "CDD2", "ISBN2", 7);
    std::shared_ptr<Usuario> u1 = nullptr;

    SUBCASE("Usuário é inexistente: deve ser lançada uma exceção"){
            REQUIRE_THROWS_AS(Gerenciador_Emprestimo::entrar_lista_espera(u1,l1), std::invalid_argument);
            REQUIRE_THROWS_WITH(Gerenciador_Emprestimo::entrar_lista_espera(u1,l1), "Erro: Esse usuário não existe.");     
    }
    // SUBCASE("Empréstimo é inexistente: deve ser lançada uma exceção"){
            
    // }
    SUBCASE("Usuário deseja entrar na lista de espera, porém o usuário está penalizado"){
        Emprestimo emprestimo;
        Gerenciador_Emprestimo::criar_penalizacao(*a1, emprestimo);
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

TEST_CASE("Testando a função que checa o estado da lista de espera do livro"){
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
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 0);
    Livro l2("Titulo2", "Autor2", "Pais2", "Editora2", 2026, "CDD2", "ISBN2", 7);
    SUBCASE("Há exemplares disponíveis para empréstimo"){
        CHECK(Gerenciador_Emprestimo::estoque_contem_livro(l2) == true);
    }
    SUBCASE("Não há exemplares disponíveis para empréstimo"){
        CHECK(Gerenciador_Emprestimo::estoque_contem_livro(l1) == false);
    }
}
#endif