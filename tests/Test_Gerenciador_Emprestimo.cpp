#ifndef TEST_EMPRESTIMO_H
#define TEST_EMPRESTIMO_H

#include <map>
#include <vector>
#include "doctest.h"
#include "Bibliotecario.hpp"
#include "Professor.hpp"
#include "Livro.hpp"
#include "Usuario.hpp"
#include "Gerenciador_Emprestimo.hpp"

TEST_CASE("Testando função que permite o empréstimo para usuário penalizado ou não") {
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario>(11, "2026000001", "senha", "Joao");

    SUBCASE("Usuario não penalizado: pode pegar empréstimo"){
        CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a1) == true);
    }
    SUBCASE("Usuario penalizado: não pode pegar empréstimo"){
        Emprestimo emprestimo;
        Gerenciador_Emprestimo::criar_penalizacao(*a1, emprestimo);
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
    
    SUBCASE("Testando quando o usuário tenta pegar um livro sem unidades disponíveis"){
        CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l9) == 0); 
    }
    SUBCASE("Testando quando usuário tenta pegar um livro emprestado, mas o usuário está penalizado"){
        Emprestimo emprestimo;
        Gerenciador_Emprestimo::criar_penalizacao(*a1, emprestimo);
        CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1) == -1);
    }
    SUBCASE("Testando a função com usuários com limite de 7 livros"){
        SUBCASE("Quando Usuario ainda não pegou o limite máximo de livros"){
            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a2) == true);
            CHECK((Gerenciador_Emprestimo::pegar_livro_emprestado(a2, l1) != 0 && Gerenciador_Emprestimo::pegar_livro_emprestado(a2, l1) != -1));
            
        }
        SUBCASE("Quando Usuário quer pegar um empréstimo, mas já pegou o limite máximo de livros: o empréstimo não será permitido e pegar empréstimo também não"){
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l1);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l2);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l3);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l4);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l5);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l6);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l7);
            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a2) == false);
            CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a2, l8) == -1);
        }     
    }
    SUBCASE("Testando a função com usuários com limite de 5 livros"){
        SUBCASE("Quando Usuario ainda não pegou o limite máximo de livros"){
            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a1) == true);
        }
        SUBCASE("Quando Aluno comum e Funcionário da UFMG querem pegar um empréstimo e já pegaram o limite máximo de livros permitido"){
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l1);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l2);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l3);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l4);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l5);
            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a2) == false);
            CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a2, l8) == -1);
        }
    }
}

TEST_CASE("Testando a função que renova empréstimo"){
   std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1);

    SUBCASE("Há o pedido de renovação de empréstimo e há unidades disponíveis do exemplar"){
       int id1 = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1);

        std::map<int, Emprestimo> emprestimos;

        auto it = emprestimos.find(id1);
        if(id1 != -1 && it != emprestimos.end()){
           Gerenciador_Emprestimo::renovar_emprestimo(it->second);
            int id2 = Gerenciador_Emprestimo::renovar_emprestimo(it->second);
        
            CHECK(id2 != 0);
            CHECK(id2 != -1);
            CHECK(id1 != id2);        
        }
    }
    SUBCASE("Há pedido de renovação de empréstimo, mas não há unidades disponíveis do exemplar"){
        std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (10, "2026000001", "senha", "Maria");
        std::shared_ptr<Usuario> a2 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
        std::shared_ptr<Usuario> a3 = std::make_shared<Usuario> (11, "2026000001", "senha", "Clara");
        Livro l2("Titulo2", "Autor2", "Pais2", "Editora2", 2026, "CDD2", "ISBN2", 2);

        Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l2);
        Gerenciador_Emprestimo::pegar_livro_emprestado(a2, l2);
        Gerenciador_Emprestimo::entrar_lista_espera(a3, l2);

        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l2);
        std::map<int, Emprestimo> emprestimos;
        auto it = emprestimos.find(id);
        Gerenciador_Emprestimo::renovar_emprestimo(it->second);
        CHECK(Gerenciador_Emprestimo::renovar_emprestimo(it->second) == 0);
    }
}

TEST_CASE("Testando a função que penaliza um usuário"){
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    Emprestimo emprestimo;
    Gerenciador_Emprestimo::criar_penalizacao(*a1, emprestimo);
    CHECK(a1->is_penalizado() == true);
}

TEST_CASE("Testando a função que chama o próximo empréstimo de um determinado livro que acaba de ser devolvido"){
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    std::shared_ptr<Usuario> a2 = std::make_shared<Usuario> (10, "2026000001", "senha", "Maria");
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 1);

    Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1);
    int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1);
    std::map<int, Emprestimo> emprestimos;
    auto it = emprestimos.find(id);

    Gerenciador_Emprestimo::entrar_lista_espera(a2, l1);

    Gerenciador_Emprestimo::devolver_emprestimo(it->second);
    std::vector<std::shared_ptr<Usuario>> lista_usuarios = l1.get_lista_espera();
    //CHECK(); tenho que percorrer o vetor e ver se a posição do usuario a2 mudou na lista de espera
}

TEST_CASE("Testando a função que retorna o status de um empréstimo"){
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1);

    int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1);
    std::map<int, Emprestimo> emprestimos;
    auto it = emprestimos.find(id);

    SUBCASE("Empréstimo em andamento: retorna verdadeiro"){
        CHECK(Gerenciador_Emprestimo::status_emprestimo(it->second) == true);
    }
    SUBCASE("Empréstimo finalizado: retorna falso"){
        Gerenciador_Emprestimo::devolver_emprestimo(it->second);
        CHECK(Gerenciador_Emprestimo::status_emprestimo(it->second) == false);
    }
}

TEST_CASE("Testando função que implementa a devolução de um empréstimo"){
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);

    SUBCASE("O empréstimo devolvido está inativado"){
        Emprestimo emprestimo;
        emprestimo.ativo = false;
        CHECK(Gerenciador_Emprestimo::devolver_emprestimo(emprestimo) == false);
    }
    SUBCASE("O empréstimo devolvido está regularizado"){
        Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1);

        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1);
        std::map<int, Emprestimo> emprestimos;
        auto it = emprestimos.find(id);

        Gerenciador_Emprestimo::devolver_emprestimo(it->second);

        CHECK(Gerenciador_Emprestimo::checar_atraso(it->second) == false);
        CHECK(it->second.usuario->is_penalizado() == false);
        CHECK(Gerenciador_Emprestimo::devolver_emprestimo(it->second) == true);
    }
    SUBCASE("O empréstimo devolvido está atrasado: a função deve penalizar o usuário"){
        Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1);

        int id = Gerenciador_Emprestimo::pegar_livro_emprestado(a1, l1);
        std::map<int, Emprestimo> emprestimos;
        auto it = emprestimos.find(id);
        it->second.data_Emprestimo -= std::chrono::hours(10*24);
        it->second.data_Devolucao -= std::chrono::hours(10*24);

        Gerenciador_Emprestimo::devolver_emprestimo(it->second);

        CHECK(Gerenciador_Emprestimo::checar_atraso(it->second) == true);
        CHECK(it->second.usuario->is_penalizado() == true);
        CHECK(Gerenciador_Emprestimo::devolver_emprestimo(it->second) == true);
    }
}

TEST_CASE("Testando função que insere o usuário na lista de espera"){
    std::shared_ptr<Usuario> a1 = std::make_shared<Usuario> (11, "2026000001", "senha", "Joao");
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 0);
    Livro l2("Titulo2", "Autor2", "Pais2", "Editora2", 2026, "CDD2", "ISBN2", 7);

    SUBCASE("Usuário deseja entrar na lista de espera, porém está penalizado"){
        Emprestimo emprestimo;
        Gerenciador_Emprestimo::criar_penalizacao(*a1, emprestimo);
        int lista1 = static_cast<int>(l1.get_lista_espera().size());

        Gerenciador_Emprestimo::entrar_lista_espera(a1, l2);

        int lista2 = static_cast<int>(l1.get_lista_espera().size());
        CHECK(lista1 == lista2);
    }
    SUBCASE("Usuário deseja entrar na lista de espera, porém há livros disponíveis em estoque"){
        int lista1 = static_cast<int>(l2.get_lista_espera().size());

        Gerenciador_Emprestimo::entrar_lista_espera(a1, l2);

        int lista2 = static_cast<int>(l2.get_lista_espera().size());
        CHECK(lista1 == lista2);
    }
    SUBCASE("Usuário deseja entrar na lista de espera, não há livros em estoque e ele está regularizado"){
        int lista1 = static_cast<int>(l2.get_lista_espera().size());

        Gerenciador_Emprestimo::entrar_lista_espera(a1, l2);

        int lista2 = static_cast<int>(l1.get_lista_espera().size());
        CHECK(lista1 < lista2);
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