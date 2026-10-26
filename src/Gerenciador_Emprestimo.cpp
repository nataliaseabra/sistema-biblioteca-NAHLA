#include "Gerenciador_Emprestimo.hpp"
#include <chrono>
#include <Acervo_Livro.hpp>
#include <map>
#include <thread>
#include <vector>
#include <memory>

int Gerenciador_Emprestimo::id_atual = 1;

std::map<int, Emprestimo> Gerenciador_Emprestimo::emprestimos;

bool Gerenciador_Emprestimo::permitir_emprestimo(std::shared_ptr<Usuario>& usuario){
    if(usuario->is_penalizado()){
        return false;
    }else{ 
        if(usuario->get_id() == 10 || usuario->get_id() == 12 || usuario->get_id() == 13){
            std::size_t limite = 7;
            if((usuario->get_Lista_Livros_Usuario().size() < limite)){
                return true;
            }else{
                return false;
            }
        }else if(usuario->get_id() == 11 || usuario->get_id() == 14){
            std::size_t limite = 5;

            if(usuario->get_Lista_Livros_Usuario().size() < limite){
                return true;
            }else{
                return false;
            }
        }
        return false;
    }
}

int Gerenciador_Emprestimo::pegar_livro_emprestado(std::shared_ptr<Usuario>& usuario, Livro& livro){
    if(permitir_emprestimo(usuario) && (estoque_contem_livro(livro))){
        if(lista_espera_livro_livre(livro)){
            livro.adicionar_usuario_lista_espera(usuario);//pra fins de organização

            usuario->inserir_livro(livro);

            Acervo_Livro acervo(livro);
            acervo.DiminuirQtdExemplares(livro.get_ISBN(), 1);

            livro.set_quantidade_disponivel(livro.get_quantidade_disponivel() - 1);

            Emprestimo emprestimo; 
            emprestimo.usuario = usuario;
            emprestimo.livro = &livro;
            emprestimo.id_emprestimo = Gerenciador_Emprestimo::id_atual;
            Gerenciador_Emprestimo::id_atual++;

            Gerenciador_Emprestimo::calcular_data_devolucao(emprestimo);

            emprestimos.emplace(emprestimo.id_emprestimo, emprestimo);

            return emprestimo.id_emprestimo;
        }else{
            deseja_entrar_lista_espera(usuario, livro);

            bool entrar = deseja_entrar_lista_espera(usuario, livro);

            if(entrar){
                entrar_lista_espera(usuario, livro);
                return 0;
            }
            return -1;
        }

    }else if((permitir_emprestimo(usuario)) && !(estoque_contem_livro(livro))){
        deseja_entrar_lista_espera(usuario, livro);

        bool entrar = deseja_entrar_lista_espera(usuario, livro);

        if(entrar){
            entrar_lista_espera(usuario, livro);
        }
        return 0;
    }else{
        std::cout << "Não foi possível completar seu empréstimo. Verifique se sua situação está regularizada.";
        return -1;
    }
}

bool Gerenciador_Emprestimo::deseja_entrar_lista_espera(std::shared_ptr<Usuario>& usuario, Livro& livro){
    // std::cout << "Não há unidades em estoque do livro " << livro.get_titulo() <<
    // " disponíveis. Deseja entrar para a lista de espera?" << std::endl;
    // //implementar conforme for compatíve
    //por enquanto retorna true
    return true;
    
}

void Gerenciador_Emprestimo::entrar_lista_espera(std::shared_ptr<Usuario>& usuario, Livro& livro){//mudança de nome de reservar_livro para entrar_lista_espera
    if(permitir_emprestimo(usuario) && !(estoque_contem_livro(livro))){
        livro.adicionar_usuario_lista_espera(usuario);

        std::cout << "Reserva efetuada com sucesso!" << std::endl;

    }else{
        std::cout << "Erro ao efetuar empréstimo, cheque se você cumpre todas as condições necessárias" << std::endl;
    }
}

int Gerenciador_Emprestimo::renovar_emprestimo(Emprestimo& emprestimo){
    devolver_emprestimo(emprestimo);

        if(lista_espera_livro_livre(*emprestimo.livro)){
        return (pegar_livro_emprestado(emprestimo.usuario, *emprestimo.livro));
    }else{
        deseja_entrar_lista_espera(emprestimo.usuario, *emprestimo.livro);

        bool entrar = deseja_entrar_lista_espera(emprestimo.usuario, *emprestimo.livro);

        if(entrar){
            entrar_lista_espera(emprestimo.usuario, *emprestimo.livro);
            return 0;
        }else{
            return -1;
        } 
    }
}

bool Gerenciador_Emprestimo::devolver_emprestimo(Emprestimo& emprestimo){
    if(status_emprestimo(emprestimo)){
        emprestimo.usuario->remover_livro(emprestimo.livro->get_ISBN());

        Acervo_Livro acervo(*emprestimo.livro);

        acervo.AcrescentarQtdExemplares(emprestimo.livro->get_ISBN(), 1);

        emprestimo.livro->set_quantidade_disponivel(emprestimo.livro->get_quantidade_disponivel() + 1);

        emprestimo.livro->remover_usuario_lista_espera(emprestimo.usuario);
        
        chamar_proximo_emprestimo(emprestimo);//problemático, onde colocar?

        gerar_data_hoje(emprestimo);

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
    std::size_t limite = livro.get_quantidade_exemplares_total();
    if (livro.get_lista_espera().size() < limite){
        return true;
    }else{
        return false;
    }
}

bool Gerenciador_Emprestimo::estoque_contem_livro(Livro& livro){
    if(livro.get_quantidade_disponivel() > 0){
        return true;
    }else{
        return false;
    }
}

void Gerenciador_Emprestimo::chamar_proximo_emprestimo(Emprestimo& emprestimo){
    emprestimo.livro->atualizar_lista_espera();

    std::vector<std::shared_ptr<Usuario>> usuario_lista = emprestimo.livro->get_lista_espera();
    
    if(usuario_lista[0] != nullptr){
        pegar_livro_emprestado(usuario_lista[0], *emprestimo.livro);
    }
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
    usuario.set_penalizado(true);
    // if(checar_atraso(emprestimo)){
    //     std::chrono::duration atraso = emprestimo.data_Devolucao_Real - emprestimo.data_Devolucao;
    //     /*estudar como implementar a parte da função que determina (em caso de atraso) que o usuário 
    //     fica penalizado por X dias (dias de atraso na devolução)
    //     */
    // }else if(emprestimo.livro_danificado){
    //     //...
    // }
}
