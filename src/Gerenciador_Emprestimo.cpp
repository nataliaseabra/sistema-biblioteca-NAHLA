#include "Gerenciador_Emprestimo.hpp"
#include "Acervo_Livro.hpp"
#include "Validador.hpp"

#include <chrono>
#include <map>
#include <thread>
#include <vector>
#include <memory>
#include <stdexcept>

int Gerenciador_Emprestimo::id_atual = 1;

std::map<int, Emprestimo> Gerenciador_Emprestimo::emprestimos;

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
            emprestimo.id_emprestimo = Gerenciador_Emprestimo::id_atual;
            Gerenciador_Emprestimo::id_atual++;

            Gerenciador_Emprestimo::calcular_data_devolucao(emprestimo);

            emprestimos.emplace(emprestimo.id_emprestimo, emprestimo);

            usuario->inserir_historico_emprestimo(emprestimo);

            if (!(lista_espera_livro_livre(livro)) && (usuario == livro.get_lista_espera().front())){//depois que o empréstimo foi feito, caso o usuário tenha vindo na lista de espera, retiramos ele de lá
                livro.remover_usuario_lista_espera(usuario);

            }

            return emprestimo.id_emprestimo;
        }
    }else{
        if(!permitir_emprestimo(usuario)){
            std::cout << "Não foi possível completar seu empréstimo. Verifique se sua situação está regularizada.";
            return -1;
        }
        if(!estoque_contem_livro(livro)){
            entrar_lista_espera(usuario, livro); // ADICIONA À LISTA DE ESPERA
            std::cout << "Não foi possível completar seu empréstimo. Verifique se há livros disponíveis.";
            return 0;
        }
        return -1; // deu erro total e o empréstimo não foi realizado
    }
}

Emprestimo* Gerenciador_Emprestimo::buscar_emprestimo(int id){
    auto it = emprestimos.find(id);
    if (it == emprestimos.end()){
        return nullptr;
    }
    return &it->second;
}

bool Gerenciador_Emprestimo::deseja_entrar_lista_espera(std::shared_ptr<Usuario>& usuario, Livro& livro){
    // std::cout << "Não há unidades em estoque do livro " << livro.get_titulo() <<
    // " disponíveis. Deseja entrar para a lista de espera?" << std::endl;
    // //implementar conforme for compatível
    //por enquanto retorna true
    return true;
    
}

void Gerenciador_Emprestimo::entrar_lista_espera(std::shared_ptr<Usuario>& usuario, Livro& livro){
    if(!Validador::validar_ponteiro_usuario(usuario)){
        throw std::invalid_argument("Erro: Esse usuário não existe.");
    }
    if(permitir_emprestimo(usuario)){
        livro.adicionar_usuario_lista_espera(usuario);

        std::cout << "Reserva efetuada com sucesso!" << std::endl;

    }else{
        std::cout << "Erro ao efetuar empréstimo, cheque se você cumpre todas as condições necessárias" << std::endl;
    }
}

void Gerenciador_Emprestimo::sair_lista_espera(std::shared_ptr<Usuario>& usuario, Livro& livro){
    if(!Validador::validar_ponteiro_usuario){
        throw std::invalid_argument("Erro: Esse usuário não existe.");
    }
    livro.remover_usuario_lista_espera(usuario);
}

int Gerenciador_Emprestimo::renovar_emprestimo(Emprestimo& emprestimo, Acervo_Livro& acervo){
    // if(!Validador::validar_emprestimo(emprestimo)){
    //     throw std::invalid_argument("Erro: Esse empréstimo não existe.");
    // }
    bool lista_vazia = lista_espera_livro_livre(*emprestimo.livro);

    if(!devolver_emprestimo(emprestimo, acervo)){
        std::cout << "Erro ao efetuar renovação de empréstimo, cheque se você cumpre todas as condições necessárias para realizar a renovação" << std::endl;
        return -1;
    }else{
        if(lista_vazia){
            return (pegar_livro_emprestado(emprestimo.usuario, *emprestimo.livro, acervo));
        }
        bool entrar = deseja_entrar_lista_espera(emprestimo.usuario, *emprestimo.livro);
        if(entrar){
            entrar_lista_espera(emprestimo.usuario, *emprestimo.livro);
            return 0;
        }
        return -1;
    }
}

bool Gerenciador_Emprestimo::devolver_emprestimo(Emprestimo& emprestimo, Acervo_Livro& acervo){
    // if(!Validador::validar_emprestimo(emprestimo)){
    //     throw std::invalid_argument("Erro: Esse empréstimo não existe.");
    // }
    if(status_emprestimo(emprestimo)){
        acervo.AcrescentarQtdDisponivel(emprestimo.livro->get_ISBN(), 1);

        emprestimo.livro->set_quantidade_disponivel(emprestimo.livro->get_quantidade_disponivel() + 1);
        
        emprestimo.usuario->remover_livro(emprestimo.livro->get_ISBN());

        gerar_data_hoje(emprestimo);

        chamar_proximo_emprestimo(emprestimo, acervo);

        if(checar_atraso(emprestimo)){
            criar_penalizacao(*emprestimo.usuario, emprestimo);
            emprestimo.ativo = false;
            return true;
        }else{
            emprestimo.ativo = false;
            return true;
        }
    }else{
        return false;
    }
}

bool Gerenciador_Emprestimo::lista_espera_livro_livre(Livro& livro){
    return (livro.get_lista_espera().empty());
}

bool Gerenciador_Emprestimo::estoque_contem_livro(Livro& livro){
    if(livro.get_quantidade_disponivel() > 0){
        return true;
    }else{
        return false;
    }
}

int Gerenciador_Emprestimo::chamar_proximo_emprestimo(Emprestimo& emprestimo, Acervo_Livro& acervo){
    // if(!Validador::validar_emprestimo(emprestimo)){
    //     throw std::invalid_argument("Erro: Esse empréstimo não existe.");
    // }
    emprestimo.livro->atualizar_lista_espera();

    if(emprestimo.livro->get_lista_espera().empty()){
        return -1;
    }
    std::vector<std::shared_ptr<Usuario>> usuario_lista = emprestimo.livro->get_lista_espera();
    std::shared_ptr<Usuario> proximo_usuario = usuario_lista.front();

    if(!proximo_usuario){//ponteiro nulo (nullptr)
        return -1;
    }
    return (pegar_livro_emprestado(proximo_usuario, *emprestimo.livro, acervo));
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
    // if(!Validador::validar_emprestimo(emprestimo)){
    //     throw std::invalid_argument("Erro: Esse empréstimo não existe.");
    // }
    std::chrono::system_clock::time_point hoje = std::chrono::system_clock::now();
    emprestimo.data_Devolucao_Real = hoje;
}

bool Gerenciador_Emprestimo::checar_atraso(const Emprestimo& emprestimo){
    // if(!Validador::validar_emprestimo(emprestimo)){
    //     throw std::invalid_argument("Erro: Esse empréstimo não existe.");
    // }
    if(emprestimo.data_Devolucao < emprestimo.data_Devolucao_Real){
        return true;
    }else{
        return false;
    }
}

bool Gerenciador_Emprestimo::status_emprestimo(Emprestimo& emprestimo){
    return emprestimo.ativo;
}

void Gerenciador_Emprestimo::criar_penalizacao(Usuario& usuario, Emprestimo& emprestimo){
    if(!Validador::validar_ponteiro_usuario){
        throw std::invalid_argument("Erro: Esse usuário não existe.");
    }
    // if(!Validador::validar_emprestimo(emprestimo)){
    //     throw std::invalid_argument("Erro: Esse empréstimo não existe.");
    // }
    usuario.set_penalizado(true); //sempre que chamada a função deve penalizar o usuario primeiro

    if(checar_atraso(emprestimo)){
        auto duracao_penalizacao = emprestimo.data_Devolucao_Real - emprestimo.data_Devolucao;

        std::chrono::system_clock::time_point hoje = std::chrono::system_clock::now();

        std::chrono::system_clock::time_point data_penalizacao = hoje + duracao_penalizacao;

        usuario.set_data_penalizacao_fim(data_penalizacao);
    
    }
    //else if(emprestimo.livro_danificado){
    // ....
    //}
}
