#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Acervo_Pessoas.hpp"
#include "Usuario.hpp"

 //g++ -std=c++11 tests/Test_Acervo_Pessoas.cpp src/Acervo_Pessoas.cpp src/Usuario.cpp -I include -o test_acervo
// .\test_acervo.exe

TEST_CASE("Testando insercao e busca de usuarios no Acervo_Pessoas") {
    Acervo_Pessoas acervo;

    // 1. Verifica se a busca em um acervo vazio retorna nullptr
    CHECK(acervo.buscarUsuarioPorLogin("alice123") == nullptr);

    // 2. Insere um usuário (id, login, senha, nome) e valida se é encontrado pelo login
    acervo.inserirUsuario(1, "alice123", "senha123", "Alice Silva");
    
    const Usuario* usuarioEncontrado = acervo.buscarUsuarioPorLogin("alice123");
    REQUIRE(usuarioEncontrado != nullptr);
    
    Usuario temp = *usuarioEncontrado; // Para checar os dados utilizando os métodos da pasta Usuario
    CHECK(temp.get_id() == 1);
    CHECK(temp.get_login() == "alice123");

    // 3. Tenta buscar um login inexistente
    CHECK(acervo.buscarUsuarioPorLogin("usuario_fantasma") == nullptr);
}

TEST_CASE("Testando remocao de usuarios no Acervo_Pessoas") {
    Acervo_Pessoas acervo;

    acervo.inserirUsuario(1, "Pedro_siap", "abc456", "Pedro Henrique");
    acervo.inserirUsuario(2, "Carlos_mat", "xyz789", "Carlos Eduardo");

    // 4. Remove um usuário existente com sucesso pelo ID
    CHECK(acervo.removerUsuarioPorId(1) == true);
    CHECK(acervo.buscarUsuarioPorLogin("Pedro_siap") == nullptr);

    // 5. Tenta remover um ID que não existe
    CHECK(acervo.removerUsuarioPorId(999) == false);

    // 6. Garante que os demais usuários continuam íntegros no acervo
    const Usuario* usuarioRestante = acervo.buscarUsuarioPorLogin("carlos_mat");
    REQUIRE(usuarioRestante != nullptr);
    
    Usuario temp = *usuarioRestante;
    CHECK(temp.get_id() == 2);
    CHECK(temp.get_login() == "carlos_mat");
}