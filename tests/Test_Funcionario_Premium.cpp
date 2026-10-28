#include "doctest.h"

#include "Funcionario_Premium.hpp"
#include "Validador.hpp"

class FP_TESTE : public Funcionario_Premium{
    public:
        FP_TESTE(int id, std::string login, std::string senha, std::string nome) : Funcionario_Premium(id, login, senha, nome) {}
        std::string exibir_dados() override{
            return "teste";
        }
};

TEST_CASE("Testando criacao do Funcionario dependendo da validacao de seus dados"){
    SUBCASE("Dados validos, dever permitira criar o funcionario"){
        REQUIRE(Validador::validar_dados(13, "1234567891234", "1234567891234", "funcionariox") == true);

        FP_TESTE funcionario_teste(13, "1234567891234", "1234567891234", "funcionariox");
        CHECK(funcionario_teste.get_id() == 13);
        CHECK(funcionario_teste.get_nome() == "funcionariox");  
    }
    SUBCASE("Dados invalidos, deve retornar falso e n permitir criar o funcionario"){
        REQUIRE(Validador::validar_dados(5, "1234567891234", "1234567891234", "funcionariox") == false);
    }
}

TEST_CASE("Testando os geters e seters de funcionario premium"){
    FP_TESTE f(13, "1234567891234", "1234567891234", "funcionariox");
    SUBCASE("Testando getters"){
        CHECK(f.get_id() == 13);
        CHECK(f.get_login() == "1234567891234");
        CHECK(f.get_senha() == "1234567891234");
        CHECK(f.get_nome() == "funcionariox"); //preciso d um get nome funcionario
        CHECK(f.is_penalizado() == false);
        CHECK(f.get_Lista_Livros_Usuario().empty() == true); //pq lista livros cmc vazia
        CHECK(f.get_pedidos_realizados().empty() == true); //cmc sem ter feito nenhum pedido
        CHECK(f.get_limite_dias() == 28); //?????
        CHECK(f.get_limite_obras() == 7); //??????????????????????????????????????????????????????????
    }
    SUBCASE("Testando setters e se fizeram efeito"){
        f.set_senha("0000000000000");
        f.set_penalizado(true);
        
        CHECK(f.set_pedidos_realizados().empty() == true);
        CHECK(f.get_senha() == "0000000000000");
        CHECK(f.is_penalizado() == true);
    }
}

/*@preciso dessa qtd informada na validacao pq eu posso querer adicionar um livro q ja esta no acervo, so aumentar a qtd dele, 
tem q verificar se ja existe ent e aq so verifica se a qtd p compra e maior q 0 msm. lembrar d falar na tela p usuario q
a outra e qtd de livros q ja tem e essa e a q quer comprar */

TEST_CASE("Testando a criacao de uma SolicitacaoCompra apos validacao dos dados"){
    SUBCASE("Dados validos, deve permitir criar a solicitacao"){
        FP_TESTE funcionarioy(13, "1234567891234", "1234567891234", "funcionarioy");
        Livro l1("tituloy", "autory", "paisy", "editoray", 1900, "666.6", "1234567891234", 10);
        Validador::validar_dados(l1, 14, 20);
        int id_pedido = Gerenciador_Pedidos::solicitar_compra_de_livros(l1, 14, 20, funcionarioy.set_pedidos_realizados(), &funcionarioy);
        int indice_real = Gerenciador_Pedidos::obter_indice_pelo_id(id_pedido, funcionarioy.get_pedidos_realizados());

        CHECK(funcionarioy.get_pedidos_realizados()[indice_real].id_pedido == 1);
        CHECK(funcionarioy.get_pedidos_realizados()[indice_real].quantidade == 20);
        CHECK(funcionarioy.get_pedidos_realizados()[indice_real].status == "Pendente");
        CHECK(funcionarioy.get_pedidos_realizados()[indice_real].preco_total == 14*20); 
    }
    SUBCASE("Dados invalidos, nao deve permitir criar solicitacao do pedido"){
        Livro l2("tituloy", "autory", "paisy", "editoray", 1900, "666.6", "1234567891234", 10);
        FP_TESTE funcionarioy(13, "1234567891234", "1234567891234", "funcionarioy");
        REQUIRE(Validador::validar_dados(l2, 14, 0) == false);
    }
}


//int Funcionario::solicitar_compra_de_livros(Livro& livro, double preco_unitario, int qtd_livros_compra)
TEST_CASE("Testando metodo solicitar_compra_de_livros"){ //isso so sera chamado no programa se passar na verificacao la
    FP_TESTE funcionarioy(13, "1234567891234", "1234567891234", "funcionarioy");
    Livro l1("tituloy", "autory", "paisy", "editoray", 1900, "666.6", "1234567891234", 10);
    REQUIRE(Validador::validar_dados(l1, 14, 20) == true);
    //livro, qtd_livros_compra, id_pedido, preco_unitario
    //Livro& livro, double preco_unitario, int qtd_livros_compra
    int id_pedido = funcionarioy.solicitar_compra_de_livros(l1, 14, 20, funcionarioy);
    int indice_real = Gerenciador_Pedidos::obter_indice_pelo_id(id_pedido, funcionarioy.get_pedidos_realizados());

    CHECK(funcionarioy.get_pedidos_realizados().size() > 0); //ver se add corretamente o livro na lista do funcionario
    CHECK(funcionarioy.get_pedidos_realizados()[indice_real].id_pedido == 2); //ver se o id recebeu valor certo d indice + 1
    CHECK(funcionarioy.get_pedidos_realizados()[indice_real].quantidade == 20);
    CHECK(funcionarioy.get_pedidos_realizados()[indice_real].status == "Pendente"); 
}

TEST_CASE("Testando metodo para gerar status pedido"){
    FP_TESTE funcionariow(13, "1234567891234", "1234567891234", "funcionarioy");
    Livro l0("titulow", "autorw", "paisw", "editoraw", 2021, "666.6", "9999999999999", 60);
    Acervo_Livro acervo(l0);
    REQUIRE(Validador::validar_dados(l0, 10, 35) == true); //inverter a ordem dois ultimos parametros d td lugar q tiver assim!
    int id_pedido = funcionariow.solicitar_compra_de_livros(l0, 10, 35, funcionariow);
    int indice_real = Gerenciador_Pedidos::obter_indice_pelo_id(id_pedido, funcionariow.get_pedidos_realizados());

    CHECK(funcionariow.get_pedidos_realizados()[indice_real].status == "Pendente"); //ver se original ta pendente msm
    funcionariow.gerar_status_pedido(id_pedido);
    std::string status_gerado = funcionariow.get_pedidos_realizados().back().status;
    CHECK((status_gerado == "Aprovado" || status_gerado == "Recusado") == true);
    std::string motivo_recusado = funcionariow.get_pedidos_realizados().back().motivo_pedido_nao_concluido;
    CHECK(motivo_recusado.empty() == true);
}

TEST_CASE("Testando metodo para atualizar status pedido"){
    FP_TESTE funcionariow(13, "1234567891234", "1234567891234", "funcionarioy");
    Livro l0("titulow", "autorw", "paisw", "editoraw", 2021, "666.6", "9999999999999", 60);
    Acervo_Livro acervo(l0);
    REQUIRE(Validador::validar_dados(l0, 20, 10) == true);
    int id_pedido = funcionariow.solicitar_compra_de_livros(l0, 20, 10, funcionariow);
    int indice_real = Gerenciador_Pedidos::obter_indice_pelo_id(id_pedido, funcionariow.get_pedidos_realizados());
    funcionariow.gerar_status_pedido(id_pedido);

    funcionariow.atualizar_status_pedido(id_pedido, "Concluido"); //o id aq e 4
    std::string status_pedido = funcionariow.consultar_status_solicitacao_livros(id_pedido);
    CHECK((status_pedido == "Concluido" || status_pedido == "Encerrado" || status_pedido == "Finalizado") == true);
    status_pedido = funcionariow.consultar_status_solicitacao_livros(id_pedido);
    std::string motivo_nao_concluido = funcionariow.get_pedidos_realizados()[indice_real].motivo_pedido_nao_concluido;
    if(status_pedido == "Encerrado"){
        CHECK(!motivo_nao_concluido.empty() == true);
    }
    else{
        CHECK(motivo_nao_concluido.empty() == true);
    }
}

TEST_CASE("Testando metodo consultar status solicitacao do pedido"){
    FP_TESTE funcionarioy(13, "1234567891234", "1234567891234", "funcionarioy");
    FP_TESTE funcionariow(13, "1234567891234", "1234567891234", "funcionarioy");
    Livro l0("titulow", "autorw", "paisw", "editoraw", 2021, "666.6", "9999999999999", 60);
    Acervo_Livro acervo(l0);
    SUBCASE("Id valido"){
        int id_pedido = funcionariow.solicitar_compra_de_livros(l0, 20, 10, funcionariow); //id 5
        int indice_real = Gerenciador_Pedidos::obter_indice_pelo_id(id_pedido, funcionariow.get_pedidos_realizados());
        funcionariow.gerar_status_pedido(id_pedido);

        
        std::string status_retornado = funcionariow.consultar_status_solicitacao_livros(id_pedido);
        CHECK((status_retornado == "Aprovado" || status_retornado == "Recusado"));
        CHECK(indice_real != -1);
    }
    SUBCASE("Id invalido"){
        int indice_real = Gerenciador_Pedidos::obter_indice_pelo_id(10, funcionariow.get_pedidos_realizados());

        CHECK(funcionariow.consultar_status_solicitacao_livros(indice_real) == "-1");
    }
}