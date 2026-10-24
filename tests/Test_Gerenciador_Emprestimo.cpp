#ifndef TEST_EMPRESTIMO_H
#define TEST_EMPRESTIMO_H

#include "doctest.h"
#include "Bibliotecario.hpp"
#include "Professor.hpp"
#include "Livro.hpp"
#include "Usuario.hpp"
#include "Gerenciador_Emprestimo.hpp"

TEST_CASE("Testando se usuario está apto a pegar empréstimo") {
    Bibliotecario b1(13, "2026000000", "senha", "Maria");
    Usuario a1 (11, "2026000001", "senha", "Joao");
    Professor p1 (12, "2026000002", "senha", "Roberta");
    SUBCASE("Usuario não penalizado: pode pegar empréstimo"){
        b1.set_penalizado(false);
        a1.set_penalizado(false);
        p1.set_penalizado(false);
        CHECK(Gerenciador_Emprestimo::permitir_emprestimo(b1) == true);
        CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a1) == true);
        CHECK(Gerenciador_Emprestimo::permitir_emprestimo(p1) == true);
    }
    SUBCASE("Usuario penalizado: não pode pegar empréstimo"){
        b1.set_penalizado(true);
        a1.set_penalizado(true);
        p1.set_penalizado(true);
        CHECK(Gerenciador_Emprestimo::permitir_emprestimo(b1) == false);
        CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a1) == false);
        CHECK(Gerenciador_Emprestimo::permitir_emprestimo(p1) == false);
    }

}

TEST_CASE("Testando se é proibido o empréstimo de livros a usuários que já pegaram o máximo de livros") {
    Bibliotecario b1(13, "2026000000", "senha", "Maria");
    Usuario a1 (11, "2026000001", "senha", "Joao");
    Usuario a2 (10, "2026000011", "senha", "Eduarda");
    Usuario f1 (14, "2026000111", "senha", "Gilberto");
    Professor p1 (12, "2026000002", "senha", "Roberta");
    Livro l1("Titulo1", "Autor1", "Pais1", "Editora1", 2026, "CDD1", "ISBN1", 7);
    Livro l2("Titulo2", "Autor2", "Pais2", "Editora2", 2026, "CDD2", "ISBN2", 7);
    Livro l3("Titulo3", "Autor3", "Pais3", "Editora3", 2026, "CDD3", "ISBN3", 7);
    Livro l4("Titulo4", "Autor4", "Pais4", "Editora4", 2026, "CDD4", "ISBN4", 7);
    Livro l5("Titulo5", "Autor5", "Pais5", "Editora5", 2026, "CDD5", "ISBN5", 7);
    Livro l6("Titulo6", "Autor6", "Pais6", "Editora6", 2026, "CDD6", "ISBN6", 7);
    Livro l7("Titulo7", "Autor7", "Pais7", "Editora7", 2026, "CDD7", "ISBN7", 7);
    Livro l8("Titulo8", "Autor8", "Pais8", "Editora8", 2026, "CDD8", "ISBN8", 7);
    
    SUBCASE("Testando Professor, Bibliotecario e Aluno de pós com limite de 7 livros"){
        SUBCASE("Quando Professor e Aluno de pós querem pegar um empréstimo e não pegaram o limite máximo de livros ainda"){
            CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a2) == true);
            CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(p1) == true);
            CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(b1) == true);
        }SUBCASE("Quando Professor, Bibliotecario e Aluno de pós querem pegar um empréstimo e pegaram o limite máximo de livros"){
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l1);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l2);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l3);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l4);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l5);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l6);
            Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l7);
            CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(a2,l8) == -1);

            Gerenciador_Emprestimo::pegar_livro_emprestado(p1,l1);
            Gerenciador_Emprestimo::pegar_livro_emprestado(p1,l2);
            Gerenciador_Emprestimo::pegar_livro_emprestado(p1,l3);
            Gerenciador_Emprestimo::pegar_livro_emprestado(p1,l4);
            Gerenciador_Emprestimo::pegar_livro_emprestado(p1,l5);
            Gerenciador_Emprestimo::pegar_livro_emprestado(p1,l6);
            Gerenciador_Emprestimo::pegar_livro_emprestado(p1,l7);
            CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(p1,l8) == -1);

            Gerenciador_Emprestimo::pegar_livro_emprestado(b1,l1);
            Gerenciador_Emprestimo::pegar_livro_emprestado(b1,l2);
            Gerenciador_Emprestimo::pegar_livro_emprestado(b1,l3);
            Gerenciador_Emprestimo::pegar_livro_emprestado(b1,l4);
            Gerenciador_Emprestimo::pegar_livro_emprestado(b1,l5);
            Gerenciador_Emprestimo::pegar_livro_emprestado(b1,l6);
            Gerenciador_Emprestimo::pegar_livro_emprestado(b1,l7);
            CHECK(Gerenciador_Emprestimo::pegar_livro_emprestado(p1,l8) == -1);
        }     
    }SUBCASE("Testando Aluno de Graduação e Funcionário da UFMG com limite de 5 livros"){
        SUBCASE("Quando Aluno comum e Funcionário da UFMG querem pegar um empréstimo e não pegaram o limite máximo de livros ainda"){
            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a1) == true);
        }SUBCASE("Quando Aluno comum e Funcionário da UFMG querem pegar um empréstimo e já pegaram o limite máximo de livros permitido"){
            
        }
    }
}
#endif