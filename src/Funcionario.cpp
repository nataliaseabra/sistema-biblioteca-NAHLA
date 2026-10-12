#include "Funcionario.hpp"
#include "cstdlib"
#include "ctime"
#include "Acervo_Livro.hpp"
#include <algorithm>

Funcionario::Funcionario(int id, std::string login, std::string senha, std::string nome, std::string siape):
 Usuario(id,login,senha,nome), SIAPE(siape){
    std::srand(std::time(nullptr)); //para gerar valores aleatorios e decidir estado dos pedidos 
 }

std::string Funcionario::get_siape(){
    return SIAPE;
}

const std::vector<Funcionario::SolicitacaoCompra>&  Funcionario::get_pedidos_realizados(){
    return pedidos_realizados;
}

int Funcionario::solicitar_compra_de_livros(Livro& livro, double preco_unitario, int qtd_livros_compra){
    int id_pedido = this->pedidos_realizados.size() + 1; //tamanho do vetor + 1 vai falar qual e o id do pedido atual

    SolicitacaoCompra novo_pedido(livro, qtd_livros_compra, id_pedido, preco_unitario); 
    //tem q conseguir verificar se criou td certo 
    pedidos_realizados.push_back(novo_pedido); //adicionando ao vetor la 
    return id_pedido; //pegar la no qt p facilitar e coloca numa variavel idpedido p chamar mais rapido
}

void Funcionario::gerar_status_pedido(const int id_pedido){
    int opcao = (std::rand()%2) + 1; //vai retornar 1 ou 2  
    switch(opcao){
        case 1: { //aq vai ser "Aprovado"
            pedidos_realizados[id_pedido-1].status = "Aprovado"; //um a menos p acessar o certo
            break;
        }
        case 2: {
            pedidos_realizados[id_pedido-1].status = "Recusado";
            break;
        }
    }
}

//c esse novo_status estando limitado, nos vamos decidir as opcoes p bibliotecario poder selecionar(la no qt!!)
//p chamar essa confere se o status pedido la esta "Aprovado ou recusado antes!!" la na hora d chamar msm, talvez
void Funcionario::atualizar_status_pedido(const int id_pedido, std::string novo_status){ //teria q chamar a d cima antes! (ai vira A/R)
    if(pedidos_realizados[id_pedido-1].status == "Aprovado"){ //o novo_status poderia ser "Concluido" ou "encerrado"(encerrado seria se desse aprovado mas n chegasse o pedido)
        pedidos_realizados[id_pedido-1].status = novo_status;
    }
    else if(pedidos_realizados[id_pedido-1].status == "Recusado"){
        int opcao = (std::rand()%6); //se add mais desculpas, alterar aq! 
        pedidos_realizados[id_pedido-1].motivo_pedido_recusado = get_motivos_pedido_recusado()[opcao]; //enfia a desculpa nos pedidos ;)

        pedidos_realizados[id_pedido-1].status = "Finalizado"; //foi recusado, e ai agr finalizaria
        // pedidos_realizados[id_pedido-1].motivo_pedido_recusado = ; //teria q chamar algo p qt ler e armazenar aq
    }

}

//aq so chama se o status do pedido for aprovado, se tiver sido recusado anteriormente ele ja foi finalizado e ate ja
//adicionou motivo de ter sido recusado nele, se chamar essa aq vai encher a desculpa d
void Funcionario::concluir_pedido(const int id_pedido, Livro& livro, Acervo_Livro& acervo){
    const Livro *livro_existe = acervo.BuscarLivro(livro.get_ISBN()); //ta c erro pq n dei pull ainda
    int qtd_pedida = pedidos_realizados[id_pedido-1].quantidade;
      
    if(pedidos_realizados[id_pedido-1].status == "Concluido"){ //se for 
        if(livro_existe != nullptr){ //se tiver, remove e add dnv no acervo p conseguir alterar a qtd total e a disponivel 
            acervo.RemoverLivroAcervo(livro.get_ISBN());
            livro.set_quantidade_exemplares_total(livro.get_quantidade_exemplares_total()+qtd_pedida);
            livro.set_quantidade_disponivel(livro.get_quantidade_disponivel()+qtd_pedida); //%se os livros pedidos ja ficam disps p usar
            acervo.InserirLivroAcervo(livro);
            //lembrar de desabilitar botao no qt qnd isso acontecer ;)
        }
        else{ //n tinha ainda no acervo
            livro.set_quantidade_exemplares_total(qtd_pedida); //n teria qtd anterior(livro n existia ainda no acervo)
            livro.set_quantidade_disponivel(qtd_pedida); //n tem nenhum disp, ja q n existia, mas add e eles ficam disponiveis
            acervo.InserirLivroAcervo(livro); 
        }
    }
    else{
        int opcao = (std::rand()%5); //tem q exibir dps o motivo la no qt
        pedidos_realizados[id_pedido-1].motivo_pedido_nao_concluido = get_motivos_pedido_nao_concluido()[opcao]; //s public na struct ent n precisa d get p acessar dps tbm
        pedidos_realizados[id_pedido-1].status = "Encerrado"; //deu algm problema e n vai chegar os livros la, se quiser o motivo
        //tem q lembrar d desbilitar botao p usuario mexer nesse pedido dnv qnd for encerrado, vai poder so olhar o status e tals
    }
}

std::string Funcionario::consultar_status_solicitacao_livros(const int id_pedido){
    return pedidos_realizados[id_pedido-1].status;
}  

//definir mais desculpas esfarrapadas
//definindo os motivos do pedido ter sido recusado, vai mostrar msm e no qt la
const std::vector <std::string> Funcionario::motivos_pedido_recusado = {
    "Pedido fora do orcamento atual da biblioteca.", "Livro muito desatualizado.", "Livro nao esta mais no catalogo da editora.", 
    "Livro esgotado e nao passivel de reposicao.", "Livro nao cumpre os requisitos didaticos atuais.", 
    "O fornecedor selecionado nao emite nota fiscal para orgaos publicos."  
};

const std::vector <std::string> Funcionario::motivos_pedido_nao_concluido = {
    "Pedido extraviado. Lamentamos, parece que seu pedido nao podera ser entregue, iremos restituir inteiramente o valor do pedido.",
    "Pedido destruido/inutilizavel. Sentimos muito ao informar que seu pedido nao sera concluido, pois houve um acidente na transportadora e este se encontra inutilizavel. O valor desembolsado sera devolvido em breve.",
    "Problema logistico na transportadora. Infelizmente, devido a problemas tecnicos nao poderemos entregar seu pedido, este tera seu valor integralmente devolvido em breve.",
    "Distancia de entrega muito longa. Nao conseguimos entregar o pedido para o endereco informado, o reembolso sera enviado logo.",
    "Greve ou paralizacao da transportadora. Informamos que a transportadora entrou em greve e nao tem previsao para retomada das atividades, iremos reembolsar o valor do seu pedido em breve."

};

const std::vector<std::string>& Funcionario::get_motivos_pedido_recusado(){
    return motivos_pedido_recusado;
}


const std::vector<std::string>& Funcionario::get_motivos_pedido_nao_concluido(){
    return motivos_pedido_nao_concluido;
}