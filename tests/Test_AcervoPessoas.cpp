#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Acervo_Pessoas.hpp"
#include "Usuario.hpp"
#include "Aluno.hpp"
#include "Professor.hpp"
#include "Bibliotecario.hpp"

TEST_CASE("Testando o construtor e busca de usuarios no Acervo_Pessoas") {
    // A ordem correta do construtor de Aluno é: (id, matricula, senha, nome, pos_graduando)
    Aluno alunoTeste(11, "alice123", "senha123", "Alice Silva", false);

    // Instancia o acervo passando o aluno pelo construtor
    Acervo_Pessoas acervo(alunoTeste);

    // 1. Valida se o aluno inserido via construtor é encontrado com sucesso buscando pelo login e ID correto (11)
    std::string loginBusca = "alice123";
    const Usuario* usuarioEncontrado = acervo.buscarUsuario(loginBusca, 11);
    
    REQUIRE(usuarioEncontrado != nullptr);
    CHECK(const_cast<Usuario*>(usuarioEncontrado)->get_login() == "alice123");

    // 2. Tenta buscar um login inexistente ou ID incorreto (deve retornar nullptr)
    std::string loginFantasma = "usuario_inexistente";
    CHECK(acervo.buscarUsuario(loginFantasma, 11) == nullptr);
}

TEST_CASE("Testando insercao posterior e remocao de usuarios no Acervo_Pessoas") {
    // Ordem correta do construtor de Professor: (id, siape, nome, senha)
    Professor prof(12, "Pedro_siap", "Pedro Henrique", "senha456"); 
    
    // Aluno criado com os 5 parâmetros corretos
    Aluno alunoCarlos(11, "Carlos_mat", "senha789", "Carlos Eduardo", false);

    // Inicializa o acervo com o professor
    Acervo_Pessoas acervo(prof);

    // Insere o aluno posteriormente usando o método inserirUsuario
    acervo.inserirUsuario(alunoCarlos);

    // 3. Remove o aluno existente pelo login ("Carlos_mat")
    CHECK(acervo.removerUsuarioPorLogin("Carlos_mat") == true);
    
    // 4. Tenta remover novamente um login que já foi deletado ou não existe
    CHECK(acervo.removerUsuarioPorLogin("Carlos_mat") == false);

    // 5. Garante que o professor continua cadastrado e intacto no acervo
    std::string loginProf = "Pedro_siap";
    const Usuario* usuarioRestante = acervo.buscarUsuario(loginProf, 12);
    REQUIRE(usuarioRestante != nullptr);
    CHECK(const_cast<Usuario*>(usuarioRestante)->get_login() == "Pedro_siap");
}