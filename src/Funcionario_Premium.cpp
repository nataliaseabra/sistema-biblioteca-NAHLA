#include "Funcionario_Premium.hpp"
#include <cstdlib>
#include <ctime>
#include "Acervo_Livro.hpp"
#include "Gerenciador_Pedidos.hpp"
// #include <algorithm> //por enquanto deixa, n acho q de problema, mas deixa assim

Funcionario_Premium::Funcionario_Premium(int id, std::string login, std::string senha, std::string nome):
 Usuario(id,login,senha,nome), SIAPE(login){
    std::srand(std::time(nullptr)); //para gerar valores aleatorios e decidir estado dos pedidos 
}

std::string Funcionario_Premium::get_siape(){
    return SIAPE;
}

const std::vector<SolicitacaoCompra>& Funcionario_Premium::get_pedidos_realizados(){
    return pedidos_realizados;
}

std::vector<SolicitacaoCompra>& Funcionario_Premium::set_pedidos_realizados(){
    return pedidos_realizados;
}

std::string Funcionario_Premium::consultar_status_solicitacao_livros(const int id_pedido){
    int indice_real = Gerenciador_Pedidos::obter_indice_pelo_id(id_pedido, this->pedidos_realizados);
    if(indice_real == -1){
        return "-1"; //lancar excecao ou ent indicar erro
    }
    return pedidos_realizados[indice_real].status;
}  

int Funcionario_Premium::solicitar_compra_de_livros(Livro& livro, double preco, int qtd_livros_compra, Funcionario_Premium& f_premium){
    return Gerenciador_Pedidos::solicitar_compra_de_livros(livro, preco, qtd_livros_compra, pedidos_realizados, &f_premium);
}

void Funcionario_Premium::gerar_status_pedido(const int id_pedido){
    Gerenciador_Pedidos::gerar_status_pedido(id_pedido, pedidos_realizados);
}

void Funcionario_Premium::atualizar_status_pedido(const int id_pedido, std::string novo_status){
    Gerenciador_Pedidos::atualizar_status_pedido(id_pedido, novo_status, pedidos_realizados);
}


