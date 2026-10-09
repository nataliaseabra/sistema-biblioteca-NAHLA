#ifndef TEST_EMPRESTIMO_H
#define TEST_EMPRESTIMO_H

#include "doctest.h"
#include "Emprestimo.hpp"

TEST_CASE("Quando o usuário tem uma penalização, então ele não consegue pegar um livro"){
    Usuario u(11, "2026000000", "ufmg", "Maria");
    Livro l()
    u.set_penalizado() = true;
    permitir_emprestimo(u,)
}
#endif