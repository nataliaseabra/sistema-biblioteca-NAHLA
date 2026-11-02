#include "doctest.h"

#include "Livro.hpp"
#include "Validador.hpp"
#include "Funcionario_Premium.hpp"

TEST_CASE("Testando criacao Livro dependendo da validacao dos dados")
{
    SUBCASE("Dados validos, deve permitir a criacao do livro")
    {
        REQUIRE(Validador::validar_dados("titulox", "autorx", "paisx", "editorax", 1900, "625.4", "1234567891234", 10) == true);

        Livro meu_livro("titulox", "autorx", "paisx", "editorax", 1900, "625.4", "1234567891234", 10);
        CHECK(meu_livro.get_titulo() == "titulox"); // ver se dados ta correto msm dps d criar
        CHECK(meu_livro.get_ISBN() == "1234567891234");
        CHECK(meu_livro.get_preco_unitario() == 0);
    }

    SUBCASE("Dados invalidos, nao deve permitir a criacao do livro")
    { // vai ser controlado por um if la
        REQUIRE(Validador::validar_dados("", "autorx", "paisx", "editorax", 1900, "625.4", "1234567891234", 10) == false);
    }
}

TEST_CASE("Testando getters e setters da classe Livro")
{
    Livro l("titulox", "autorx", "paisx", "editorax", 1900, "625.4", "1234567891234", 10);
    SUBCASE("Testando os getters")
    {
        CHECK(l.get_titulo() == "titulox");
        CHECK(l.get_autor() == "autorx");
        CHECK(l.get_pais() == "paisx");
        CHECK(l.get_editora() == "editorax");
        CHECK(l.get_ano() == 1900);
        CHECK(l.get_CDD() == "625.4");
        CHECK(l.get_ISBN() == "1234567891234");
        CHECK(l.get_quantidade_exemplares_total() == 10);
        CHECK(l.get_quantidade_disponivel() == l.get_quantidade_exemplares_total()); // tem q ser iguais inicialmente
        CHECK(l.get_preco_unitario() == 0);                                          // d inicio cmc c preco zero, so se setar dps muda algo
        CHECK(l.get_lista_espera().empty() == true);
    }

    SUBCASE("Testando os setters/alteradores e depois se as modificações foram feitas corretamente")
    {
        l.set_preco_unitario(50);
        l.set_quantidade_exemplares_total(12);
        l.set_quantidade_disponivel(5);
       
        // int id, std::string login, std::string senha, std::string nome
        std::shared_ptr<Usuario> usuario_teste = std::make_shared<Usuario>(11, "2026888888", "2026888888", "usuariox");
        l.adicionar_usuario_lista_espera(usuario_teste);
        CHECK(l.get_lista_espera().empty() == false); // conferir se adicionou o usuario la direito
        l.remover_usuario_lista_espera(usuario_teste);
        CHECK(l.get_lista_espera().empty() == true);

        CHECK(l.get_preco_unitario() == 50);
        CHECK(l.get_quantidade_disponivel() == 5);
        CHECK(l.get_quantidade_exemplares_total() == 12);

        l.set_quantidade_disponivel(0); //tem q tirar desse antes p n dar erro por emprestados ser maior q a qtd atual do livro
        l.set_quantidade_exemplares_total(0); // aq ta ok
        CHECK(l.get_quantidade_exemplares_total() == 0);
    }

    SUBCASE("Testando os setters com valores invalidos")
    {
        double valor_l = l.get_preco_unitario();
        REQUIRE_THROWS_WITH(l.set_preco_unitario(-2), "Erro: Preco informado invalido");
        CHECK(l.get_preco_unitario() == valor_l); // ver se n altera, na logica la e so falar q n mudou preco pq invalido ;)

        // int qtd_total = l.get_quantidade_exemplares_total();
        // l.set_quantidade_exemplares_total(0); // aq ta ok ainda ///////////////////////////////
        // CHECK(l.get_quantidade_exemplares_total() == 0); /////////////////
        REQUIRE_THROWS_WITH(l.set_quantidade_exemplares_total(-1), "Erro: Quantidade nao pode ser negativa");
        CHECK(l.get_quantidade_exemplares_total() != -1);

        int qtd_disponivel = l.get_quantidade_disponivel();
        REQUIRE_THROWS_WITH(l.set_quantidade_disponivel(100), "Erro: Quantidade disponivel invalida");
        CHECK(l.get_quantidade_disponivel() == qtd_disponivel);
        REQUIRE_THROWS_WITH(l.set_quantidade_disponivel(-6), "Erro: Quantidade disponivel invalida");
        ////////////////////////////////////////
        //PAREI POR AQ QND TAVA COLOCANDO AS EXCECOES LA
        CHECK(l.get_quantidade_disponivel() != -6);

        l.set_quantidade_exemplares_total(15);
        l.set_quantidade_disponivel(7);
        REQUIRE_THROWS_WITH(l.set_quantidade_exemplares_total(5), "Erro: Quantidade total menor que a disponivel");
    }
}

// void Livro::adicionar_usuario_lista_espera(std::shared_ptr<Usuario> usuario)
TEST_CASE("Testando metodos de adicionar e remover usuario lista de espera")
{
    SUBCASE("Adicionar usuario e remover ele, estando na lista")
    {
        Livro l("titulox", "autorx", "paisx", "editorax", 1900, "625.4", "1234567891234", 10);
        std::shared_ptr<Usuario> u = std::make_shared<Usuario>(11, "2026888888", "2026888888", "usuariox");
        CHECK(l.get_lista_espera().size() == 0);
        l.adicionar_usuario_lista_espera(u);
        CHECK(l.get_lista_espera().size() == 1);
        l.remover_usuario_lista_espera(u);
        CHECK(l.get_lista_espera().size() == 0);
    }
    SUBCASE("Tentar adicionar um usuario nulo"){
        Livro l("titulox", "autorx", "paisx", "editorax", 1900, "625.4", "1234567891236", 10);
        std::shared_ptr<Usuario> usuario_nulo = nullptr;
        CHECK(l.get_lista_espera().size() == 0);
        REQUIRE_THROWS_WITH(l.adicionar_usuario_lista_espera(usuario_nulo), "Erro: Usuario invalido");
        CHECK(l.get_lista_espera().size() == 0);
    }
    SUBCASE("Tentar adicionar um usuario que ja esta na lista"){
        Livro l("titulox", "autorx", "paisx", "editorax", 1900, "625.4", "1234547891236", 10);
        std::shared_ptr<Usuario> usuario = std::make_shared<Usuario>(11, "2026888888", "2026888888", "usuariox");
        CHECK(l.get_lista_espera().size() == 0);
        l.adicionar_usuario_lista_espera(usuario);
        CHECK(l.get_lista_espera().size() == 1);
        REQUIRE_THROWS_WITH(l.adicionar_usuario_lista_espera(usuario), "Erro: Usuario ja esta na lista de espera");
        CHECK(l.get_lista_espera().size() == 1);

    }
    SUBCASE("Tentar remover um usuario sem ele estar na lista")
    {
        Livro l("titulox", "autorx", "paisx", "editorax", 1900, "625.4", "1234567891234", 10);
        std::shared_ptr<Usuario> x = std::make_shared<Usuario>(11, "2026888888", "2026888888", "usuariox");
        std::shared_ptr<Usuario> y = std::make_shared<Professor>(12, "2026555555", "2026555555", "usuarioy");
        std::shared_ptr<Usuario> z = std::make_shared<Bibliotecario>(13, "2026444444", "2026444444", "usuarioz");
        l.adicionar_usuario_lista_espera(x);
        l.adicionar_usuario_lista_espera(y);
        CHECK(l.get_lista_espera().size() == 2);
        REQUIRE_THROWS_WITH(l.remover_usuario_lista_espera(z), "Erro: Usuario nao esta na lista de espera");
        CHECK(l.get_lista_espera().size() == 2); // continua igual a qtd de pessoas na lista
    }
    SUBCASE("Tentar remover um usuario invalido(nullptr)")
    {
        Livro l("titulox", "autorx", "paisx", "editorax", 1900, "625.4", "1234567891234", 10);
        std::shared_ptr<Usuario> x = std::make_shared<Usuario>(11, "2026888888", "2026888888", "usuariox");
        std::shared_ptr<Usuario> y = std::make_shared<Professor>(12, "2026555555", "2026555555", "usuarioy");
        std::shared_ptr<Usuario> usuario_nulo = nullptr;
        l.adicionar_usuario_lista_espera(x);
        l.adicionar_usuario_lista_espera(y);
        CHECK(l.get_lista_espera().size() == 2);
        REQUIRE_THROWS_WITH(l.remover_usuario_lista_espera(usuario_nulo), "Erro: Usuario invalido");
        CHECK(l.get_lista_espera().size() == 2);
    }
}

TEST_CASE("Testando metodo de atualizar lista de espera")
{
    Livro l("titulox", "autorx", "paisx", "editorax", 1900, "625.4", "1234567891234", 10);
    std::shared_ptr<Usuario> x = std::make_shared<Professor>(12, "2026888888", "2026888888", "usuariox");
    std::shared_ptr<Usuario> y = std::make_shared<Bibliotecario>(13, "2026888887", "2026888888", "usuariox");
    std::shared_ptr<Usuario> w = std::make_shared<Usuario>(11, "2026888886", "2026888888", "usuariox");
    std::shared_ptr<Usuario> z = std::make_shared<Usuario>(14, "2026888885", "2026888888", "usuariox");
    std::shared_ptr<Usuario> f = std::make_shared<Professor>(12, "1234567891234", "1234567891234", "professory");
    std::shared_ptr<Usuario> usuario_nulo = nullptr;
    l.adicionar_usuario_lista_espera(x);
    l.adicionar_usuario_lista_espera(y);
    l.adicionar_usuario_lista_espera(f);
    l.adicionar_usuario_lista_espera(w);
    l.adicionar_usuario_lista_espera(z);
    l.get_lista_espera_modificavel()[3] = usuario_nulo;
    x->set_conta_ativa(false);
    y->set_conta_ativa(false);
    w->set_conta_ativa(false);
    // l.get_lista_espera_modificavel()[3] = nullptr;
    l.atualizar_lista_espera();
    CHECK(l.get_lista_espera().size() == 2); // e so sobraram 2.. o f e o z
}

TEST_CASE("Testando metodo formatar para impressao"){
    Livro l("titulox", "autorx", "paisx", "editorax", 1900, "625.4", "1234567891234", 10);
    std::string resultado = l.formatar_para_exibicao();

    std::string esperada = "Titulo: titulox\n"
                           "Autor: autorx\n"
                           "Pais: paisx\n"
                           "Editora: editorax\n"
                           "Ano de publicacao: 1900\n"
                           "CDD: 625.4\n"
                           "ISBN: 1234567891234\n"
                           "Quantidade exemplares totais: 10\n"
                           "Quantidade disponivel: 10";
    CHECK(resultado == esperada); 
}
   

// TEST_CASE("Exibir livro") //falta implementar ainda

// git stash -> ele armazena tds modificacoes do seu codigo e guarda elas p vc conseguir dar o pull(untracked files n, mas so add -u)
// git pull
// git stash pop

//validador, usuario, funcionario_premium