#include "Gerenciador_Emprestimo.hpp"
#include "Acervo_Livro.hpp"
#include "Validador.hpp"
#include "Conexao_bd.hpp"

#include <chrono>
#include <algorithm>
#include <map>
#include <thread>
#include <vector>
#include <memory>
#include <stdexcept>

int Gerenciador_Emprestimo::id_atual = 1;

std::map<int, Emprestimo> Gerenciador_Emprestimo::emprestimos;

std::map<std::string, std::vector<std::string>> Gerenciador_Emprestimo::reservas;

bool Gerenciador_Emprestimo::permitir_emprestimo(std::shared_ptr<Usuario>& usuario){
    if(!Validador::validar_ponteiro_usuario(usuario)){
        throw std::invalid_argument("Erro: Esse usuário não existe.");
    }
    if(usuario->is_penalizado()){
        return false;
    }else{ 
        if((usuario->get_id() == 10) || (usuario->get_id() == 12) || (usuario->get_id() == 13)){
            if((static_cast<int>(usuario->get_Lista_Livros_Usuario().size()) < 7)){
                return true;
            }
            return false;
        }else if((usuario->get_id() == 11) || (usuario->get_id() == 14)){
            if(static_cast<int>(usuario->get_Lista_Livros_Usuario().size()) < 5){
                return true;
            }
            return false;
        }
        return false;
    }
}

int Gerenciador_Emprestimo::pegar_livro_emprestado(std::shared_ptr<Usuario>& usuario, Livro& livro, Acervo_Livro& acervo){
    if(!Validador::validar_ponteiro_usuario(usuario)){
        throw std::invalid_argument("Erro: Esse usuário não existe.");
    }
    if(permitir_emprestimo(usuario) && (estoque_contem_livro(livro))){
        if(lista_espera_livro_livre(livro) || (usuario == livro.get_lista_espera().front())){
            acervo.DiminuirQtdDisponivel(livro.get_ISBN(), 1);

            usuario->inserir_livro(livro);

            livro.set_quantidade_disponivel(livro.get_quantidade_disponivel() - 1);

            Emprestimo emprestimo {}; 
            emprestimo.usuario = usuario;
            emprestimo.livro = &livro;
            emprestimo.isbn = livro.get_ISBN();
            emprestimo.id_emprestimo = Gerenciador_Emprestimo::id_atual;
            Gerenciador_Emprestimo::id_atual++;

            Gerenciador_Emprestimo::calcular_data_devolucao(emprestimo);

            adicionar_emprestimos(emprestimo);

            usuario->inserir_historico_emprestimo(emprestimo);

            if(!(lista_espera_livro_livre(livro)) && (usuario == livro.get_lista_espera().front())){//depois que o empréstimo foi feito, caso o usuário tenha vindo na lista de espera, retiramos ele de lá
                Conexao_bd::removerListaEspera(livro.get_ISBN(), usuario->get_login());
                livro.remover_usuario_lista_espera(usuario);

                std::vector<std::string>& lista = reservas[usuario->get_login()];
                auto it = std::find(lista.begin(), lista.end(), livro.get_ISBN());
                if(it != lista.end()){
                    lista.erase(it);
                }
            }
            Conexao_bd::InserirEmprestimo(emprestimo);
            return emprestimo.id_emprestimo;
        }
    }else{
        if(!permitir_emprestimo(usuario)){
            // std::cout << "Não foi possível completar seu empréstimo. Verifique se sua situação está regularizada.";
            return -1;
        }
        if(!estoque_contem_livro(livro)){
            entrar_lista_espera(usuario, livro); // ADICIONA À LISTA DE ESPERA
            // std::cout << "Não foi possível completar seu empréstimo. Verifique se há livros disponíveis.";
            return 0;
        }
    }
    return -1; // deu erro total e o empréstimo não foi realizado
}

void Gerenciador_Emprestimo::adicionar_emprestimos(Emprestimo& emprestimo){
    emprestimos.emplace(emprestimo.id_emprestimo, emprestimo);
}

Emprestimo* Gerenciador_Emprestimo::buscar_emprestimo(int id){
    //e se o id for maior que a quantidade de empréstimos realizados de vdd?
    auto it = emprestimos.find(id);
    if (it == emprestimos.end()){
        return nullptr;
    }
    return &it->second;
}

void Gerenciador_Emprestimo::entrar_lista_espera(std::shared_ptr<Usuario>& usuario, Livro& livro){
    if(!Validador::validar_ponteiro_usuario(usuario)){
        throw std::invalid_argument("Erro: Esse usuário não existe.");
    }
    for(const std::shared_ptr<Usuario>& usuario_na_lista : livro.get_lista_espera()){//evita que o usuário entre duas vezes na lista de espera
        if(usuario_na_lista->get_login() == usuario->get_login()){
            return;
        }
    }
    if(permitir_emprestimo(usuario)){
        livro.adicionar_usuario_lista_espera(usuario);
        Conexao_bd::adicionarListaEspera(livro.get_ISBN(), usuario->get_login());
        adicionar_reservas(usuario, livro);

    }// else{
    //     std::cout << "Erro ao efetuar empréstimo, cheque se você cumpre todas as condições necessárias" << std::endl;
    // }
}

void Gerenciador_Emprestimo::adicionar_reservas(std::shared_ptr<Usuario>& usuario, const Livro& livro){
    reservas[usuario->get_login()].push_back(livro.get_ISBN());
}

void Gerenciador_Emprestimo::sair_lista_espera(std::shared_ptr<Usuario>& usuario, Livro& livro){
    if(!Validador::validar_ponteiro_usuario(usuario)){
        throw std::invalid_argument("Erro: Esse usuário não existe.");
    }
    bool encontrado = false;
    for(const std::shared_ptr<Usuario>& usuario_encontrado : livro.get_lista_espera()){
        if(usuario == usuario_encontrado){
            encontrado = true;
            break;
        }
    }
    if(encontrado){
        Conexao_bd::removerListaEspera(livro.get_ISBN(), usuario->get_login());
        livro.remover_usuario_lista_espera(usuario);
        std::vector<std::string>& lista = reservas[usuario->get_login()];
        auto it = std::find(lista.begin(), lista.end(), livro.get_ISBN());
        if(it != lista.end()){
            lista.erase(it);
        }
        return;
    }
    return;
}

int Gerenciador_Emprestimo::renovar_emprestimo(Emprestimo& emprestimo, Acervo_Livro& acervo){
    if(!Validador::validar_parametros_emprestimo(emprestimo)){
        throw std::invalid_argument("Erro: Esse empréstimo não é válido.");
    }
    if(!Validador::validar_emprestimo_existe(emprestimo.id_emprestimo)){
        throw std::invalid_argument("Erro: Empréstimo não encontrado.");
    }

    bool atraso = (std::chrono::system_clock::now() > emprestimo.data_Devolucao);
    if(atraso || emprestimo.usuario->is_penalizado()){
        return -1;
    }
    bool lista_vazia = lista_espera_livro_livre(*emprestimo.livro);

    if(!devolver_emprestimo(emprestimo, acervo)){
        // std::cout << "Erro ao efetuar renovação de empréstimo, cheque se você cumpre todas as condições necessárias para realizar a renovação" << std::endl;
        return -1;
    }else{
        if(lista_vazia){
            Conexao_bd::atualizarEmprestimo(emprestimo);
            return (pegar_livro_emprestado(emprestimo.usuario, *emprestimo.livro, acervo));
        }
            entrar_lista_espera(emprestimo.usuario, *emprestimo.livro);
            return 0;
    }
}

bool Gerenciador_Emprestimo::devolver_emprestimo(Emprestimo& emprestimo, Acervo_Livro& acervo){
    if(!Validador::validar_parametros_emprestimo(emprestimo)){
        throw std::invalid_argument("Erro: Esse empréstimo não é válido.");
    }
    if(!Validador::validar_emprestimo_existe(emprestimo.id_emprestimo)){
        throw std::invalid_argument("Erro: Empréstimo não encontrado.");
    }

    if(status_emprestimo(emprestimo)){
        emprestimo.usuario->remover_livro(emprestimo.livro->get_ISBN());

        if(!emprestimo.devolucao_solicitada){
            gerar_data_hoje(emprestimo);
        }

        if(checar_atraso(emprestimo)){
            criar_penalizacao(*emprestimo.usuario, emprestimo);
        }
        emprestimo.ativo = false;

        if(emprestimo.livro_inutilizavel == false){ 
            acervo.AcrescentarQtdDisponivel(emprestimo.livro->get_ISBN(), 1);

            emprestimo.livro->set_quantidade_disponivel(emprestimo.livro->get_quantidade_disponivel() + 1);
            
            chamar_proximo_emprestimo(emprestimo, acervo);
        }
        Conexao_bd::atualizarEmprestimo(emprestimo);
        return true;
    }else{
        return false;
    }
}

bool Gerenciador_Emprestimo::lista_espera_livro_livre(Livro& livro){
    return(livro.get_lista_espera().empty());
}

bool Gerenciador_Emprestimo::estoque_contem_livro(Livro& livro){
    return(livro.get_quantidade_disponivel() > 0);
}

int Gerenciador_Emprestimo::chamar_proximo_emprestimo(Emprestimo& emprestimo, Acervo_Livro& acervo){
    emprestimo.livro->atualizar_lista_espera();

    if(emprestimo.livro->get_lista_espera().empty()){
        return -1;
    }
    std::vector<std::shared_ptr<Usuario>> usuario_lista = emprestimo.livro->get_lista_espera();
    std::shared_ptr<Usuario> proximo_usuario = usuario_lista.front();

    if(!proximo_usuario){
        return -1;
    }
    return(pegar_livro_emprestado(proximo_usuario, *emprestimo.livro, acervo));
}

void Gerenciador_Emprestimo::calcular_data_devolucao(Emprestimo& emprestimo){
    std::chrono::system_clock::time_point hoje = std::chrono::system_clock::now();
    emprestimo.data_Emprestimo = hoje;

    if(emprestimo.usuario->get_id() == 11 || emprestimo.usuario->get_id() == 14){
        emprestimo.data_Devolucao = emprestimo.data_Emprestimo + std::chrono::hours(24*14);

    }else if(emprestimo.usuario->get_id() == 10 || emprestimo.usuario->get_id() == 12 || 
    emprestimo.usuario->get_id() == 13){
        emprestimo.data_Devolucao = emprestimo.data_Emprestimo + std::chrono::hours(24*28);
    
    }
}

void Gerenciador_Emprestimo::gerar_data_hoje(Emprestimo& emprestimo){
    std::chrono::system_clock::time_point hoje = std::chrono::system_clock::now();
    emprestimo.data_Devolucao_Real = hoje;
}

bool Gerenciador_Emprestimo::checar_atraso(const Emprestimo& emprestimo){
    if(!Validador::validar_parametros_emprestimo(emprestimo)){
        throw std::invalid_argument("Erro: Esse empréstimo não é válido.");
    }
    if(!Validador::validar_emprestimo_existe(emprestimo.id_emprestimo)){
        throw std::invalid_argument("Erro: Empréstimo não encontrado.");
    }

    if(emprestimo.data_Devolucao < emprestimo.data_Devolucao_Real){
        return true;
    }else{
        return false;
    }
}

bool Gerenciador_Emprestimo::status_emprestimo(Emprestimo& emprestimo){
    if(!Validador::validar_parametros_emprestimo(emprestimo)){
        throw std::invalid_argument("Erro: Esse empréstimo não é válido.");
    }
    if(!Validador::validar_emprestimo_existe(emprestimo.id_emprestimo)){
        throw std::invalid_argument("Erro: Empréstimo não encontrado.");
    }

    return emprestimo.ativo;
}

void Gerenciador_Emprestimo::criar_penalizacao(Usuario& usuario, Emprestimo& emprestimo){
    if(!Validador::validar_parametros_emprestimo(emprestimo)){
        throw std::invalid_argument("Erro: Esse empréstimo não é válido.");
    }
    if(&usuario != emprestimo.usuario.get()){
        throw std::invalid_argument("Erro: Esse empréstimo não pertence a esse usuário.");
    }
    if(checar_atraso(emprestimo)){
        usuario.set_penalizado(true);

        auto duracao_penalizacao = emprestimo.data_Devolucao_Real - emprestimo.data_Devolucao;

        std::chrono::system_clock::time_point hoje = std::chrono::system_clock::now();

        std::chrono::system_clock::time_point data_penalizacao = hoje + duracao_penalizacao;

        usuario.set_data_penalizacao_fim(data_penalizacao);
        
    }
}

std::vector<Emprestimo> Gerenciador_Emprestimo::emprestimos_do_usuario(const std::string& login){
    std::vector<Emprestimo> versao_final;
    for(const auto& it : emprestimos){
        const Emprestimo& emprestimo = it.second;

        if(emprestimo.usuario != nullptr && emprestimo.usuario->get_login() == login){
            versao_final.push_back(emprestimo);
        }
    }
    return versao_final;
}

std::vector<std::string> Gerenciador_Emprestimo::reservas_do_usuario(const std::string& login){
    auto it = reservas.find(login);
    if(it == reservas.end()){
        return std::vector<std::string>();
    }
    return it->second;
}

void Gerenciador_Emprestimo::penalizar_livro_danificado(Usuario& usuario, Emprestimo& emprestimo, std::string estado_livro){
    if(!Validador::validar_parametros_emprestimo(emprestimo)){
        throw std::invalid_argument("Erro: Esse empréstimo não é válido.");
    }
    if(&usuario != emprestimo.usuario.get()){
        throw std::invalid_argument("Erro: Esse empréstimo não pertence a esse usuário.");
    }
    if(emprestimo.livro_danificado){
        Data hoje = std::chrono::system_clock::now();
        auto duracao_penalizacao = std::chrono::system_clock::now();
        if(estado_livro == "Amassado"){
            duracao_penalizacao = hoje + std::chrono::hours(4*24);
        }
        else if(estado_livro == "Molhado"){
            duracao_penalizacao = hoje + std::chrono::hours(6*24);
        }
        else if(estado_livro == "Paginas faltando"){
            duracao_penalizacao = hoje + std::chrono::hours(8*24);
        }
        else if(estado_livro == "Inutilizavel"){
            usuario.set_penalizado(false);
            auto data_fim = std::chrono::system_clock::time_point{};
            usuario.set_data_penalizacao_fim(data_fim);
            return; 
        }
        else{
            return; 
        }

        if(duracao_penalizacao > usuario.get_data_penalizacao_fim()){
            usuario.set_data_penalizacao_fim(duracao_penalizacao);
        }
        usuario.set_penalizado(true);
    }
}

bool Gerenciador_Emprestimo::solicitar_devolucao(int id_emprestimo){
    Emprestimo* emprestimo = buscar_emprestimo(id_emprestimo);
    if(emprestimo == nullptr || !emprestimo->ativo || emprestimo->devolucao_solicitada){
        return false;
    }
    emprestimo->devolucao_solicitada = true;
    gerar_data_hoje(*emprestimo);
    Conexao_bd::atualizarEmprestimo(*emprestimo);
    return true;

}

std::vector<Emprestimo> Gerenciador_Emprestimo::devolucoes_pendentes(){
    std::vector<Emprestimo> devolucoes_pendentes;
    for(const auto& it : emprestimos){
        const Emprestimo& emprestimo = it.second;
        if(emprestimo.ativo && emprestimo.devolucao_solicitada){
            devolucoes_pendentes.push_back(emprestimo);
        }
    }
    return devolucoes_pendentes;
}

bool Gerenciador_Emprestimo::recusar_devolucao(int id_emprestimo){
    Emprestimo* emprestimo = buscar_emprestimo(id_emprestimo);
    if(emprestimo == nullptr || !emprestimo->ativo || !emprestimo->devolucao_solicitada){
        return false;
    }
    emprestimo->devolucao_solicitada = false;
    emprestimo->data_Devolucao_Real = std::chrono::system_clock::time_point();
    Conexao_bd::atualizarEmprestimo(*emprestimo);
    return true;
}

void Gerenciador_Emprestimo::limpar_dados_emprestimos(){
    emprestimos.clear();
    reservas.clear();
    id_atual = 1;
}
