#include "Emprestimo.hpp"

bool Emprestimo::permitir_emprestimo(Usuario& usuario){ //obs:retirada do parametro livro
    if (usuario.is_penalizado()){
        return false;
    }else{
        if((usuario.getID() == 10) && (usuario.get_Lista_Livros_Usuario().size() < 7)){
            return true;
        }else if((usuario.getID() >= 11) && (usuario.getID() <= 13) && (usuario.get_Lista_Livros_Usuario() < 5)){
            return true;
        }
    }
}
void Emprestimo::pegar_livro_emprestado(Usuario& usuario, Livro& livro){
    if(this->permitir_emprestimo(usuario)){
        if(checar_estoque_livro(livro)){
            
        }
    }
    /*
    checar se há livro em estoque
    se não: não permite o empréstimo & chama a função checar_reserva_livro
    se sim: realiza o emprestimo
    no ultimo caso: temos que adicionar o livro aos livros de usuario, 
    retirar uma unidade do exemplar do estoque, registrar na lista do livro que esse usuario o pegou */
}

void Emprestimo::reservar_livro(Usuario& usuario, Livro& livro){
    //adiciona o usuário à lista de reservas do livro
    // como? criar uma lista dentro de livro contendo usuarios?
}

bool Emprestimo:: checar_reserva_livro(Livro& livro){
    /*esperar criação de lista para cada livro que não tem unidades de exemokares disponíveis 
    //vai na lista de reservas do livro e vê se há alguém nessa lista
    //se sim: return true
    se não retorna falso*/
}

bool Emprestimo::checar_estoque_livro(Livro& livro){
    if(livro.get_quantidade_disponivel() > 0){
        return true;
    }else{
        return false;
    }
}

void Emprestimo::devolver_emprestimo(Usuario& usuario, Livro& livro){
    /*retira-se o livro da lista de livros do usuário, aumentamos a quantidade de exemplares deste livro
    checar há atraso,
    se sim: chamar criar_penalização 
    */
}

void Emprestimo::calcular_data_devolucao(Usuario& usuario, Livro& livro){
    //usando usuario.get_ID() (DEVE SER CRIADO)
}

void Emprestimo::status_emprestimo(Usuario& usuario, Livro& livro){
    /*se o livro estiver na fila do aluno: printar Livro ainda em empréstimo
    se o livro não estiver na fila do aluno: printar Livro devolvido
    */
}

void Emprestimo::criar_penalizacao(Usuario& usuario){
    /*checa se o empréstimo está atrasado,
    se sim: usuario.set_Penalização() torna-se verdadeiro
    se não: tudo fica tranquilo*/
    //deve ser chamado após a devolução
}
