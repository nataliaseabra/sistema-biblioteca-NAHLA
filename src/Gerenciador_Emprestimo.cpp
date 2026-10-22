#include "Gerenciador_Emprestimo.hpp"
#include <chrono>
#include <map>
#include <memory>

int id_atual = 0;

std::map< int, Emprestimo> emprestimos;

bool Gerenciador_Emprestimo::permitir_emprestimo(Usuario& usuario){ //obs:retirada do parametro livro
    if (usuario.is_penalizado()){
        return false;
    }else{
        if((usuario.get_id() == 10 || usuario.get_id() == 12) && (usuario.get_Lista_Livros_Usuario().size() < 7)){
            return true;
        }else if(((usuario.get_id() == 11) || (usuario.get_id() == 13)) && (usuario.get_Lista_Livros_Usuario().size() < 5)){
            return true;
        }else{
            return false;
        }
    }
}
int Gerenciador_Emprestimo::pegar_livro_emprestado(Usuario& usuario, Livro& livro){
    if(Gerenciador_Emprestimo::permitir_emprestimo(usuario) && (checar_estoque_livro(livro))){
       usuario.inserir_livro(livro);

        livro.set_quantidade_disponivel(livro.get_quantidade_disponivel() - 1);

        Emprestimo emprestimo; 

        emprestimo.id_emprestimo = Gerenciador_Emprestimo::id_atual;
        Gerenciador_Emprestimo::id_atual++;

        calcular_data_devolucao(emprestimo);

        return emprestimo.id_emprestimo;
        
    }else{
        std::cout << "Não foi possível realizar o empréstimo." << std::endl;
    }
}

void Gerenciador_Emprestimo::reservar_livro(Usuario& usuario, Livro& livro){
    if(Gerenciador_Emprestimo::permitir_emprestimo(usuario) && !(checar_estoque_livro(livro))){
        livro.adicionar_usuario_lista_espera(std::shared_ptr<Usuario>& usuario);

        std::cout << "Reserva efetuada com sucesso!" << std::endl;
    }else{
        std::cout << "Erro ao efetuar empréstimo, cheque se você cumpre todas as condições necessárias" << std::endl;
    }
}

bool Gerenciador_Emprestimo:: checar_reserva_livro(Usuario& usuario, Livro& livro){
    if (livro.get_lista_espera().size() == 0){
        return true;
    }else{
        reservar_livro(usuario, livro);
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

    if(checar_atraso(emprestimo)){
        criar_penalizacao(*(emprestimo.usuario));
        emprestimo.ativo == false;
        return true;
    }else{
        emprestimo.ativo == false;
        return true;}
    
}

void Gerenciador_Emprestimo::calcular_data_devolucao(Emprestimo& emprestimo){
    //std::chrono::system_clock::time_point::now();
    
}

bool Gerenciador_Emprestimo::checar_atraso(const Emprestimo& emprestimo){
    emprestimo.data_Devolucao_Real = std::chrono::system_clock::now();
    if(emprestimo.data_Devolucao < emprestimo.data_Devolucao_Real){
        return true;
    }else{
        return false;
    }
}

bool Gerenciador_Emprestimo::status_emprestimo(Emprestimo& emprestimo){
    return emprestimo.ativo;
}

void Gerenciador_Emprestimo::criar_penalizacao(Usuario& usuario){
    usuario.set_penalizado(true);
}
