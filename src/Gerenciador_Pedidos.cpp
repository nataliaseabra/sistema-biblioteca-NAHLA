#include "Gerenciador_Pedidos.hpp"
#include "Validador.hpp"
#include "Funcionario_Premium.hpp"
#include "Conexao_bd.hpp"

int Gerenciador_Pedidos::id_atual = 0;
std::vector<SolicitacaoCompra> Gerenciador_Pedidos::pedidos_globais;


int Gerenciador_Pedidos::obter_indice_pelo_id(int id_pedido, const std::vector <SolicitacaoCompra>& pedidos_funcionario){
    if(Validador::is_id_pedido_valido(id_pedido, pedidos_funcionario) == false){
        return -1; 
    }
    
    for(size_t i = 0; i < pedidos_funcionario.size(); i++){
        if(pedidos_funcionario[i].id_pedido == id_pedido){
            return static_cast<int>(i);
        }
    }
    return -1; 
}


int Gerenciador_Pedidos::solicitar_compra_de_livros(Livro& livro, double preco_unitario, int qtd_livros_compra, 
    std::vector<SolicitacaoCompra>& pedidos_funcionario, Funcionario_Premium* dono_pedido){
        if(dono_pedido == nullptr){
            return -1; 
        }
    Gerenciador_Pedidos::id_atual++; 

    SolicitacaoCompra novo_pedido(livro, qtd_livros_compra, id_atual, preco_unitario); 
    novo_pedido.dono_pedido = dono_pedido;
    novo_pedido.login_dono = dono_pedido->get_login(); 

   
    pedidos_globais.push_back(novo_pedido);
    pedidos_funcionario.push_back(novo_pedido);

    Conexao_bd::inserirPedido(novo_pedido); 

    return id_atual; 
}

void Gerenciador_Pedidos::gerar_status_pedido(const int id_pedido, std::vector<SolicitacaoCompra>& pedidos_funcionario){
    if(Validador::is_id_pedido_valido(id_pedido, pedidos_funcionario) == false){ 
        throw std::runtime_error("Erro: Este id de pedido nao pentence a esse funcionario");
    }

    int indice_real = obter_indice_pelo_id(id_pedido, pedidos_funcionario);
    int indice_global = obter_indice_pelo_id(id_pedido, pedidos_globais);

    if(pedidos_funcionario[indice_real].status != "Pendente"){
        throw std::runtime_error("Erro: Status do pedido atual invalido, verifique se ja realizou o pedido anteriormente");
    }
   
    int opcao = (std::rand()%2) + 1; 
    switch(opcao){
        case 1: { 
            pedidos_globais[indice_global].status = "Aprovado"; 
            pedidos_funcionario[indice_real].status = "Aprovado"; 
            break;
        }
        case 2: {
            pedidos_globais[indice_global].status = "Recusado";
            pedidos_funcionario[indice_real].status = "Recusado";
            break;
        }
    }
    Conexao_bd::atualizarPedido(pedidos_globais[indice_global]);
}

void Gerenciador_Pedidos::atualizar_status_pedido(const int id_pedido, std::string novo_status, std::vector<SolicitacaoCompra>& pedidos_funcionario){ 
    if(Validador::is_id_pedido_valido(id_pedido, pedidos_funcionario) == false){
        throw std::runtime_error("Erro: Este id de pedido nao pentence a esse funcionario");
    }
   
    int indice_real = obter_indice_pelo_id(id_pedido, pedidos_funcionario);
    int indice_global = obter_indice_pelo_id(id_pedido, pedidos_globais);
    
    if(pedidos_funcionario[indice_real].status != "Aprovado" && pedidos_funcionario[indice_real].status != "Recusado"){
        throw std::runtime_error("Erro: Status do pedido invalido, verifique se o status do pedido ja foi gerado anteriormente");
    }

    if(pedidos_funcionario[indice_real].status == "Aprovado"){ 
        pedidos_globais[indice_global].status = novo_status;
        pedidos_funcionario[indice_real].status = novo_status;
        Conexao_bd::atualizarPedido(pedidos_globais[indice_global]);
    }
    else if(pedidos_funcionario[indice_real].status == "Recusado"){
        int opcao = (std::rand()%6); 
        pedidos_globais[indice_global].motivo_pedido_recusado = get_motivos_pedido_recusado()[opcao];
        pedidos_funcionario[indice_real].motivo_pedido_recusado = get_motivos_pedido_recusado()[opcao]; 

        pedidos_globais[indice_global].status = "Finalizado";
        pedidos_funcionario[indice_real].status = "Finalizado"; 
        Conexao_bd::atualizarPedido(pedidos_globais[indice_global]);
    }
}

void Gerenciador_Pedidos::concluir_pedido(const int id_pedido, Livro& livro, Acervo_Livro& acervo, std::vector <SolicitacaoCompra>& pedidos_funcionario){
    if(Validador::is_id_pedido_valido(id_pedido, pedidos_funcionario) == false){ 
        throw std::runtime_error("Erro: Este id de pedido nao pentence a esse funcionario");
    }

    int indice_real = obter_indice_pelo_id(id_pedido, pedidos_funcionario);
    int indice_global = obter_indice_pelo_id(id_pedido, pedidos_globais);
    

    const Livro *livro_existe = acervo.BuscarLivro(livro.get_ISBN());
    int qtd_pedida = pedidos_funcionario[indice_real].quantidade;
    std::string isbn = pedidos_funcionario[indice_real].livro.get_ISBN();
      
    if(pedidos_funcionario[indice_real].status == "Concluido"){ 
        if(pedidos_funcionario[indice_real].ja_catalogado == true){
            throw std::runtime_error("Erro: este pedido já foi catalogado");
        }
        if(livro_existe != nullptr){ 
            acervo.AcrescentarQtdExemplares(isbn, qtd_pedida);
            acervo.AcrescentarQtdDisponivel(isbn, qtd_pedida); 
            acervo.AcrescentarQtdTotal(qtd_pedida);
            pedidos_funcionario[indice_real].ja_catalogado = true; 
            pedidos_globais[indice_global].ja_catalogado = true;
            return;
        }
        
        else{ 
            livro.set_quantidade_exemplares_total(qtd_pedida);
            livro.set_quantidade_disponivel(qtd_pedida); 
            acervo.InserirLivroAcervo(livro); 
            pedidos_funcionario[indice_real].ja_catalogado = true;
            pedidos_globais[indice_global].ja_catalogado = true;
            return;
        }
    }
    else if(pedidos_funcionario[indice_real].status != "Finalizado"){ 
        int opcao = (std::rand()%5); 
        pedidos_globais[indice_global].motivo_pedido_nao_concluido = get_motivos_pedido_nao_concluido()[opcao];
        pedidos_funcionario[indice_real].motivo_pedido_nao_concluido = get_motivos_pedido_nao_concluido()[opcao]; 
        pedidos_funcionario[indice_real].status = "Encerrado"; 
    }
    Conexao_bd::atualizarPedido(pedidos_globais[indice_global]);
}

const std::vector <std::string> Gerenciador_Pedidos::motivos_pedido_recusado = {
    "Pedido fora do orçamento atual da biblioteca.", "Livro muito desatualizado.", "Livro não está mais no catálogo da editora.", 
    "Livro esgotado e não passível de reposiço.", "Livro não cumpre os requisitos didáticos atuais.", 
    "O fornecedor selecionado não emite nota fiscal para órgaos públicos."  
};

const std::vector <std::string> Gerenciador_Pedidos::motivos_pedido_nao_concluido = {
    "Pedido extraviado.","Pedido destruido/inutilizavel", "Problema logistico na transportadora.","Distancia de entrega muito longa.",
    "Greve ou paralizacao da transportadora."

};

const std::vector<std::string>& Gerenciador_Pedidos::get_motivos_pedido_recusado(){
    return motivos_pedido_recusado;
}

const std::vector<std::string>& Gerenciador_Pedidos::get_motivos_pedido_nao_concluido(){
    return motivos_pedido_nao_concluido;
}

const std::vector <SolicitacaoCompra>& Gerenciador_Pedidos::get_pedidos_globais(){
    return pedidos_globais;
}

std::vector <SolicitacaoCompra>& Gerenciador_Pedidos::get_pedidos_globais_modificavel(){
    return pedidos_globais;
}

int Gerenciador_Pedidos::get_id_atual(){
    return id_atual;
}

void Gerenciador_Pedidos::adicionar_pedido_vetor(SolicitacaoCompra& pedido){
    pedidos_globais.push_back(pedido);
    if(pedido.id_pedido >= id_atual){
        id_atual = pedido.id_pedido + 1;
    }
}

void Gerenciador_Pedidos::carregar_pedidos_do_funcionario(Funcionario_Premium& funcionario){
    std::vector<SolicitacaoCompra>& vetor = funcionario.set_pedidos_realizados();
    vetor.clear();
    for(auto& pedido : pedidos_globais){
        if(pedido.login_dono == funcionario.get_login()){
            pedido.dono_pedido = &funcionario;
            vetor.push_back(pedido);
        }
    }
}