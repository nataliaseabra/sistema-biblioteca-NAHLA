#include "Bibliotecario.hpp"

Bibliotecario::Bibliotecario(int id, std::string login, std::string senha, std::string nome, std::string siape): 
Funcionario(id,login,senha,nome,siape){}

Usuario* Bibliotecario::buscar_usuario_sistema(int id, int login, std::string nome){
    //prof tinha falado d algm mecanismo d busca c log d n, conferir la 
}

void Bibliotecario::catalogar_livro(Acervo_Livro& acervo, Livro& livro){
    bool is_ja_catalogado = false;
    // for(Livro l: acervo.lista){
    //     if(l.get_ISBN()  == livro.get_ISBN()){
    //         //livro ja esta no acervo(ja foi cadastrado la)
                //is_ja_catalogado = true;
                // break;
    //     }
    // }
    // if(is_ja_catalogado){
    //     //avisar q ja esta no acervo e talvez falar a qtd de exemplares q tem daquele livro e qnts disponiveis dele
    // }
    // else{
    //     // acervo.InserirLivro(livro); //essa funcao tem q incrementar a qtd total daquele livro e a qtd total d livros do acervo la(melhor ainda, se for, MUDAR FUNCAO ATUALIZAR STATUS PEDIDO EM FUNCIONARIO)
    //     //ou ent fazer isso aq msm 
    // } 
}

Usuario* Bibliotecario::buscar_usuario_sistema(int id, int login, std::string nome){
    
}

bool Bibliotecario::validar_dados_bibliotecario(std::string nome, int id, std::string login, std::string senha, std::string siape){
    return Funcionario::validar_dados_funcionario(id, login, senha, nome, siape);
}

//o bibliotecario msm ja tem acesso a funcao de validar dados do funcionario pq herda dele, ent pd usar ela msm p validar na hora 
//d criar o bibliotecario 