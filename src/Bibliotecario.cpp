#include "Bibliotecario.hpp"
#include "Gerenciador_Emprestimo.hpp"
#include "Acervo_Pessoas.hpp"
#include "Validador.hpp"
#include <memory>
#include <stdexcept>

Bibliotecario::Bibliotecario(int id, std::string login, std::string senha, std::string nome): 
Funcionario_Premium(id,login,senha,nome){}

void Bibliotecario::concluir_pedido(const int id_pedido, Livro& livro, Acervo_Livro& acervo, 
    std::vector<SolicitacaoCompra>& pedidos_funcionario){
    Gerenciador_Pedidos::concluir_pedido(id_pedido, livro, acervo, pedidos_funcionario);
}

void Bibliotecario::catalogar_livro(int id_pedido, Acervo_Livro& acervo, Livro& livro){
    auto& globais = Gerenciador_Pedidos::get_pedidos_globais_modificavel();
    int indice_global = Gerenciador_Pedidos::obter_indice_pelo_id(id_pedido, globais);

    if(indice_global == -1 || globais[indice_global].status != "Concluido"){
        throw std::runtime_error("Erro: Pedido invalido ou nao concluído, nao e possivel catalogar");
    }
    concluir_pedido(id_pedido, livro, acervo, globais);
}


const Usuario* Bibliotecario::buscar_usuario_sistema(int id, std::string login, Acervo_Pessoas& acervo_pessoas){
    const Usuario* usuario_existe = acervo_pessoas.buscarUsuario(login, id);
    if(usuario_existe == nullptr){
        return nullptr;
    }
    return usuario_existe;
}

int Bibliotecario::consultar_estoque_livro(Livro& livro, Acervo_Livro& acervo){
    const Livro *livro_existe = acervo.BuscarLivro(livro.get_ISBN());
    if(livro_existe == nullptr){
        return -1; 
    }
    return livro_existe->get_quantidade_exemplares_total();
}


int Bibliotecario::realizar_emprestimo(std::shared_ptr<Usuario>& usuario, Livro& livro, Acervo_Livro& acervo){  
    if(usuario == nullptr){
            throw std::invalid_argument("Erro: Usuario invalido");
    }
    int resultado = Gerenciador_Emprestimo::pegar_livro_emprestado(usuario, livro, acervo);
    if(resultado == -1){
        throw std::runtime_error("Erro: Nao foi possivel realizar o emprestimo. Verifique se o usuario esta penalizado");
    }
    else if(resultado == 0){
        return 0; 
    }
    return resultado;
}


void Bibliotecario::devolver_emprestimo(std::shared_ptr<Usuario>& usuario, Acervo_Livro& acervo, std::string estado_livro,
    Emprestimo& emprestimo){
        
    if(estado_livro == "Inutilizavel"){
        emprestimo.livro_inutilizavel = true; 
    }
    if(!Gerenciador_Emprestimo::devolver_emprestimo(emprestimo, acervo)){
        throw std::invalid_argument("Erro: Emprestimo invalido");
    }

    if(estado_livro != "Regular"){
        emprestimo.livro_danificado = true;
        livro_danificado(emprestimo.livro->get_ISBN(), *usuario, acervo, estado_livro, emprestimo); 
    }
}

void Bibliotecario::livro_danificado(std::string isbn, Usuario& usuario, Acervo_Livro& acervo, std::string estado_livro,
    Emprestimo& emprestimo){
    if(Validador::is_texto_valido(estado_livro) ==  false){
        throw std::invalid_argument("Erro: Estado do livro invalido");
    }

    const Livro* livro_existe = acervo.BuscarLivro(isbn);

    if(livro_existe != nullptr){ 
        if(estado_livro == "Amassado"){ 
           Gerenciador_Emprestimo::penalizar_livro_danificado(usuario, emprestimo, estado_livro); 
        }
        else if(estado_livro == "Molhado"){
           Gerenciador_Emprestimo::penalizar_livro_danificado(usuario, emprestimo, estado_livro);
        }
        else if(estado_livro == "Paginas faltando"){
           Gerenciador_Emprestimo::penalizar_livro_danificado(usuario, emprestimo, estado_livro);
        }
        else if(estado_livro == "Inutilizavel"){
           Gerenciador_Emprestimo::penalizar_livro_danificado(usuario, emprestimo, estado_livro);
            bool era_ultimo = (livro_existe->get_quantidade_exemplares_total() == 1);
            acervo.DiminuirQtdExemplares(isbn, 1); 
            usuario.set_conta_ativa(false); 
            if(!era_ultimo){
                acervo.DiminuirQtdTotal(1); 
            }
        }
    }
}

std::string Bibliotecario::exibir_dados(){
    return "Nome: " + this->get_nome() + "\nId: " + std::to_string(this->get_id()) + "\nQuantidade pedidos realizados: " 
    + std::to_string(this->get_pedidos_realizados().size());
}