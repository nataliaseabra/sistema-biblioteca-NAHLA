#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "Usuario.hpp"

TEST_CASE("Teste do construtor de usuário"){
    Usuario Usuario_teste(11, "176893214470", "ax45#", "Ana");

    CHECK(Usuario_teste.get_id() == 11);
    CHECK(Usuario_teste.get_login() == "176893214470");
    CHECK(Usuario_teste.get_senha() == "ax45#");
    CHECK(Usuario_teste.get_nome() == "Ana");
}
TEST_CASE("Criar livro e remover em seguida"){

    Livro Livro_teste("tituloX", "autorX", "Venezuela", "editoraX", 2000 , "CDDrandom", "ISBNrandom", 1);
    Usuario Usuario_teste(11, "1000000000000", "senhaX", "nomeX");

    Usuario_teste.inserir_livro(Livro_teste);

    CHECK(Usuario_teste.get_Lista_Livros_Usuario().size() == 1);

    Usuario_teste.remover_livro(Livro_teste.get_ISBN());

    CHECK(Usuario_teste.get_Lista_Livros_Usuario().size() == 0);
}

