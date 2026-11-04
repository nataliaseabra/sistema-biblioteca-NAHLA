#include "doctest.h"
#include "Acervo_Pessoas.hpp"
#include "Usuario.hpp"
#include "Professor.hpp"
#include "Bibliotecario.hpp"

TEST_CASE("Testando o construtor e busca de usuarios no Acervo_Pessoas")
{

    // Essa parte preenche os dados de um novo aluno na memória para que ele possa ser inserido no acervo
    Usuario alunoTeste(11, "alice123", "senha123", "Alice Silva");

    // Instancia o acervo passando o aluno pelo construtor
    Acervo_Pessoas acervo(alunoTeste);

    // 1. Valida se o aluno inserido via construtor é encontrado com sucesso buscando pelo login e ID correto (11)
    std::string loginBusca = "alice123";
    const Usuario *usuarioEncontrado = acervo.buscarUsuario(loginBusca, 11);

    REQUIRE(usuarioEncontrado != nullptr);
    CHECK(const_cast<Usuario *>(usuarioEncontrado)->get_login() == "alice123");

    // 2. Tenta buscar um login inexistente ou ID incorreto (deve retornar nullptr)
    //std::string loginFantasma = "usuario_inexistente";
    //CHECK(acervo.buscarUsuario(loginFantasma, 11) == nullptr);

    // Limpeza para não afetar os próximos testes (já que os mapas são estáticos)
    acervo.removerUsuarioPorLogin("alice123", 11);
}

TEST_CASE("Testando insercao posterior e remocao de usuarios no Acervo_Pessoas")
{

    Professor prof(12, "Pedro_siap", "Pedro Henrique", "senha456");

    Usuario alunoCarlos(11, "Carlos_mat", "senha789", "Carlos Eduardo");

    // Inicializa o acervo com o professor
    Acervo_Pessoas acervo(prof);

    // Insere o aluno posteriormente usando o método inserirUsuario adequado
    acervo.inserirUsuario(alunoCarlos);

    // 3. Remove o aluno existente pelo login ("Carlos_mat") e seu ID correspondente (11)
    CHECK(acervo.removerUsuarioPorLogin("Carlos_mat", 11) == true);

    // 4. Tenta remover novamente um login que já foi deletado ou não existe
    CHECK(acervo.removerUsuarioPorLogin("Carlos_mat", 11) == false);

    // 5. Garante que o professor continua cadastrado e ok no acervo (ID = 12)
    std::string loginProf = "Pedro_siap";
    const Usuario *usuarioRestante = acervo.buscarUsuario(loginProf, 12);
    REQUIRE(usuarioRestante != nullptr);
    CHECK(const_cast<Usuario *>(usuarioRestante)->get_login() == "Pedro_siap");

    // Limpeza final do professor cadastrado
    acervo.removerUsuarioPorLogin("Pedro_siap", 12);
}

//Novo TEST_CASE para exceções e defensiva
TEST_CASE("Testando excecoes e programacao defensiva") {
    Acervo_Pessoas acervo;
    
    // Tentar buscar um usuário inexistente deve lançar a exceção personalizada
    CHECK_THROWS_AS(acervo.buscarUsuario("login_inexistente", 11), UsuarioNaoEncontradoException&);
    
    // Tentar passar um login vazio deve lançar invalid_argument (Programação Defensiva)
    CHECK_THROWS_AS(acervo.buscarUsuario("", 11), std::invalid_argument&);
}