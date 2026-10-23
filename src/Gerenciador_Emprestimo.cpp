#include "Gerenciador_Emprestimo.hpp"
#include <chrono>
#include <map>
#include <memory>

int id_atual = 0;

std::map< int, Emprestimo> emprestimos;

bool Gerenciador_Emprestimo::permitir_emprestimo(std::shared_ptr<Usuario>& usuario){
    if (usuario->is_penalizado()){
        return false;
    }else{ 
        if((usuario->get_id() == 10 || usuario->get_id() == 12 || usuario->get_id() == 13) && 
        (usuario->get_Lista_Livros_Usuario().size() < 7)){
            return true;
        }else if((usuario->get_id() == 11 || usuario->get_id() == 14) && 
        (usuario->get_Lista_Livros_Usuario().size() < 5)){
            return true;
        }else{
            return false;
        }
    }
}
int Gerenciador_Emprestimo::pegar_livro_emprestado(std::shared_ptr<Usuario>& usuario, Livro& livro){
    if(Gerenciador_Emprestimo::permitir_emprestimo(usuario) && (checar_estoque_livro(livro))){
        if(livro.get_lista_espera().size() == 0){
            livro.adicionar_usuario_lista_espera(usuario); //pra fins de organização

            usuario->inserir_livro(livro);

            livro.set_quantidade_disponivel(livro.get_quantidade_disponivel() - 1);

            Emprestimo emprestimo; 
            emprestimo.usuario = usuario;
            emprestimo.livro = &livro;
            emprestimo.id_emprestimo = Gerenciador_Emprestimo::id_atual;
            Gerenciador_Emprestimo::id_atual++;

            Gerenciador_Emprestimo::calcular_data_devolucao(emprestimo);

            return emprestimo.id_emprestimo;
        }else{
            Gerenciador_Emprestimo::deseja_entrar_lista_espera(usuario, livro);

            bool entrar = deseja_entrar_lista_espera(usuario, livro);

            if(entrar){
                entrar_lista_espera(usuario, livro);
            }
        }

    }else if((permitir_emprestimo(usuario)) && !(checar_estoque_livro(livro))){
        Gerenciador_Emprestimo::deseja_entrar_lista_espera(usuario, livro);

        bool entrar = deseja_entrar_lista_espera(usuario, livro);

        if(entrar){
            entrar_lista_espera(usuario, livro);
        }
        return -1;
    }else{
        std::cout << "Não foi possível completar seu empréstimo. Verifique se sua situação está regularizada.";
        return -1;
    }
}

bool Gerenciador_Emprestimo::deseja_entrar_lista_espera(std::shared_ptr<Usuario>& usuario, Livro& livro){
    std::cout << "Não há unidades em estoque do livro " << livro.get_titulo() <<
    " disponíveis. Deseja entrar para a lista de espera?" << std::endl;
    //implementar conforme for compatível
    
}

void Gerenciador_Emprestimo::entrar_lista_espera(std::shared_ptr<Usuario>& usuario, Livro& livro){//mudança de nome de reservar_livro para entrar_lista_espera
    if(Gerenciador_Emprestimo::permitir_emprestimo(usuario) && !(checar_estoque_livro(livro))){
        livro.adicionar_usuario_lista_espera(usuario);

        std::cout << "Reserva efetuada com sucesso!" << std::endl;

    }else{
        std::cout << "Erro ao efetuar empréstimo, cheque se você cumpre todas as condições necessárias" << std::endl;
    }
}

int Gerenciador_Emprestimo::renovar_emprestimo(Emprestimo& emprestimo){
    if(emprestimo.livro->get_lista_espera().size() == 0){
        emprestimo.usuario->remover_livro(emprestimo.livro->get_ISBN());
        emprestimo.livro->set_quantidade_disponivel(emprestimo.livro->get_quantidade_disponivel() + 1);

        return (Gerenciador_Emprestimo::pegar_livro_emprestado(emprestimo.usuario, *emprestimo.livro));
    }else{
        deseja_entrar_lista_espera(emprestimo.usuario, *emprestimo.livro);
        bool entrar = deseja_entrar_lista_espera(emprestimo.usuario, *emprestimo.livro);
        if(entrar){
            entrar_lista_espera(emprestimo.usuario, *emprestimo.livro);
        }
    }
}

bool Gerenciador_Emprestimo::checar_reserva_livro(std::shared_ptr<Usuario>& usuario, Livro& livro){
    if (livro.get_lista_espera().size() == 0){
        return true;
    }else{
        entrar_lista_espera(usuario, livro);
        return false;
    }
}

bool Gerenciador_Emprestimo::checar_estoque_livro(Livro& livro){
    if(livro.get_quantidade_disponivel() > 0){
        return true;
    }else{
        return false;
    }
}

bool Gerenciador_Emprestimo::devolver_emprestimo(Emprestimo& emprestimo){
    emprestimo.usuario->remover_livro(emprestimo.livro->get_ISBN());

    emprestimo.livro->set_quantidade_disponivel(emprestimo.livro->get_quantidade_disponivel() + 1);

    emprestimo.livro->remover_usuario_lista_espera(emprestimo.usuario);
    
    Gerenciador_Emprestimo::chamar_proximo_emprestimo(emprestimo);

    if(checar_atraso(emprestimo)){
        criar_penalizacao((emprestimo.usuario));
        emprestimo.ativo == false;
        return true;
    }else{
        emprestimo.ativo == false;
        return true;}
    
}
//checar como faremos!
void chamar_proximo_emprestimo(Emprestimo& emprestimo){
    emprestimo.livro->atualizar_lista_espera();

    emprestimo.livro->get_lista_espera().begin();
    
    //Como fazer essa chamada garantindo que pegaremos o próximo usuário da lista?  
    //Gerenciador_Emprestimo::pegar_emprestimo(usuario, *emprestimo.livro);

}
void Gerenciador_Emprestimo::calcular_data_devolucao(Emprestimo& emprestimo){
    //std::chrono::system_clock::time_point::now();
    
}

bool Gerenciador_Emprestimo::checar_atraso(const Emprestimo& emprestimo){
    //emprestimo.data_Devolucao_Real = std::chrono::system_clock::now();
    if(emprestimo.data_Devolucao < emprestimo.data_Devolucao_Real){
        return true;
    }else{
        return false;
    }
}

bool Gerenciador_Emprestimo::status_emprestimo(Emprestimo& emprestimo){
    return emprestimo.ativo;
}

void Gerenciador_Emprestimo::criar_penalizacao(std::shared_ptr<Usuario> usuario){
    usuario->set_penalizado(true);
}
