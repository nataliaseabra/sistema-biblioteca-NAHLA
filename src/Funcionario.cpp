#include "../include/Funcionario.hpp"
#include "cstdlib"
#include "ctime"

Funcionario::Funcionario(int id, int login, std::string senha, std::string nome, std::string siape):
 Usuario(id,login,senha,nome), SIAPE(siape){
    std::srand(std::time(nullptr)); //para gerar valores aleatorios e decidir estado dos pedidos 
 }

std::string Funcionario::get_siape(){
    return SIAPE;
}

int Funcionario::solicitar_compra_de_livros(Livro& livro, double preco, int qtd_livros_compra){
    if(qtd_livros_compra < 0 || preco < 0){
        return 1; //valores invalidos, o livro se for nullptr ja vai dar erro msm pq e referencia
    }
    int id_pedido = this->pedidos_realizados.size() + 1; //tamanho do vetor + 1 vai falar qual e o id do pedido atual
    // std::string isbn = livro.get_ISBN(); //algm lugar tem q validar se ta nos livros cadastrados
    double preco_total = preco * qtd_livros_compra;


    SolicitacaoCompra novo_pedido(id_pedido, livro, qtd_livros_compra, preco_total); 
    //tem q conseguir verificar se criou td certo 
    pedidos_realizados.push_back(novo_pedido); //adicionando ao vetor la 
}

void Funcionario::atualizar_status_pedido(const int id_pedido, Livro& livro, Acervo_Livro& acervo){
    int opcao = (std::rand()%2) + 1; //vai retornar 1 ou 2  ;)
    switch(opcao){
        case 1: //aq vai ser "Aprovado"
            pedidos_realizados[id_pedido-1].status = "Aprovado"; //um a menos p acessar o 
            //add o livro no acervo, acrescentar qtd livros total e tbm ao criar o objeto desse livro colocar a qtd q acrescentou
            // acervo.Inserirlivro(livro); p conseguir acesso preciso q esteja public e fora d uma struct, no acervo livro;
            //talvez esse inserir livro ja possa fazer o da linha d baixo tbm!!!! 
            livro.set_quantidade_exemplares_total(pedidos_realizados[id_pedido].quantidade); //vai passar a qtd nova d exemplares_total
            //tem q salvar la no banco d dados o livro 
            break;
        case 2: //aq vai ser "Recusado"
            pedidos_realizados[id_pedido-1].status = "Recusado"; //n acontece nada 
            break;
    }
}

std::string Funcionario::consultar_status_solicitacao_livros(const int id_pedido){
    return pedidos_realizados[id_pedido-1].status;
}  


