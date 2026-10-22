#ifndef TEST_EMPRESTIMO_H
#define TEST_EMPRESTIMO_H

#include "doctest.h"
#include "Bibliotecario.hpp"
#include "Professor.hpp"
#include "Aluno.hpp"
#include "Livro.hpp"
#include "Gerenciador_Emprestimo.hpp"

TEST_CASE("Testando se usuario está apto a pegar empréstimo") {
    Bibliotecario b1(13, "2026000000", "senha", "Maria");
    Aluno a1 (11, "2026000001", "senha", "Joao", false);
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
    Aluno a1 (11, "2026000001", "senha", "Joao", false);
    Aluno a2 (10, "2026000011", "senha", "Eduarda", true);
    Professor p1 (12, "2026000002", "senha", "Roberta");
    SUBCASE("Testando Professor e Aluno de pós com limite de 7 livros"){
        SUBCASE("Quando Professor e Aluno de pós querem pegar um empréstimo e não pegaram o limite máximo de livros ainda"){
            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a2) == true);
            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(p1) == true);
        }SUBCASE("Quando Professor e Aluno querem pegar um empréstimo e pegaram o limite máximo de livros"){

        }
    
    }
    SUBCASE("Testando Aluno comum e Bibliotecário com limite de 5 livros"){
        SUBCASE("Quando Aluno comum e Bibliotecário querem pegar um empréstimo e não pegaram o limite máximo de livros ainda"){
            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(a1) == true);
            CHECK(Gerenciador_Emprestimo::permitir_emprestimo(b1) == true);
        }SUBCASE("Quando Aluno comum e Bibliotecário querem pegar um empréstimo e já pegaram o limite máximo de livros permitido"){
            
        }
    }
}
#endif