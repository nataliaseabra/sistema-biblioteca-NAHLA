#include "Bibliotecario.hpp"
#include "Gerenciador_Emprestimo.hpp"
#include "Acervo_Pessoas.hpp"
#include "Validador.hpp"
#include <memory>
#include <algorithm>
#include <stdexcept>

Bibliotecario::Bibliotecario(int id, std::string login, std::string senha, std::string nome): 
Funcionario_Premium(id,login,senha,nome){}

void Bibliotecario::concluir_pedido(const int id_pedido, Livro& livro, Acervo_Livro& acervo, 
    std::vector<SolicitacaoCompra>& pedidos_funcionario){
    Gerenciador_Pedidos::concluir_pedido(id_pedido, livro, acervo, pedidos_funcionario);
}

void Bibliotecario::catalogar_livro(int id_pedido, Acervo_Livro& acervo, Livro& livro){
    const auto& globais = Gerenciador_Pedidos::get_pedidos_globais();
    int indice_global = Gerenciador_Pedidos::obter_indice_pelo_id(id_pedido, globais);

    if(indice_global == -1 || globais[indice_global].status != "Concluido"){
        throw std::runtime_error("Erro: Pedido invalido ou nao concluído, nao e possivel catalogar");
        // return; 
    }

    Funcionario_Premium* dono = globais[indice_global].dono_pedido;
    if(dono == nullptr){
        throw std::invalid_argument("Erro: Dono do pedido invalido");
        // return;
    }

    std::vector<SolicitacaoCompra>& vetor_do_dono = dono->set_pedidos_realizados();
    concluir_pedido(id_pedido, livro, acervo, vetor_do_dono);
}

//tirei o , std::string nome daqui pq tava implicando
const Usuario* Bibliotecario::buscar_usuario_sistema(int id, std::string login, Acervo_Pessoas& acervo_pessoas){
    const Usuario* usuario_existe = acervo_pessoas.buscarUsuario(login, id);
    if(usuario_existe == nullptr){
        return nullptr;
    }
    return usuario_existe;
}

// void Bibliotecario::salvar_registro_livro(const Livro& livro){
//     //banco d dados, n sei mexer
// } 

int Bibliotecario::consultar_estoque_livro(Livro& livro, Acervo_Livro& acervo){
    const Livro *livro_existe = acervo.BuscarLivro(livro.get_ISBN());
    if(livro_existe == nullptr){
        return -1; //tem q indicar erro la pq livro n tava no acervo e n pode consultar o estoque
    }
    return livro_existe->get_quantidade_exemplares_total();
}


////////////////////////////////coloquei excecao em realizar emprestimo e em devolver empresrtimo, tratar isso nos testes, 
//criar eles tbm ne ;-;
int Bibliotecario::realizar_emprestimo(std::shared_ptr<Usuario>& usuario, Livro& livro, Acervo_Livro& acervo){ //aparentemente n tem como esse 
    //usuario ser nulo, ja conferi 
    //na hora de pegar o emprestimo p ele nascer valido
    if(usuario == nullptr){
            throw std::invalid_argument("Erro: Usuario invalido");
    }
    int resultado = Gerenciador_Emprestimo::pegar_livro_emprestado(usuario, livro, acervo);
    if(resultado == -1){
        throw std::runtime_error("Erro: Nao foi possivel realizar o emprestimo. Verifique se o usuario esta penalizado");
    }
    else if(resultado == 0){
        return 0; //foi p lista d espera la
    }
    return resultado;
}


void Bibliotecario::devolver_emprestimo(std::shared_ptr<Usuario>& usuario, Acervo_Livro& acervo, std::string estado_livro,
    Emprestimo& emprestimo){
        
    if(estado_livro == "Inutilizavel"){
        emprestimo.livro_inutilizavel = true; //p conseguir controlar se vai chamar a lista de espera ou n ao devolver o livro
    }
    if(!Gerenciador_Emprestimo::devolver_emprestimo(emprestimo, acervo)){
        throw std::invalid_argument("Erro: Emprestimo invalido");
    }

    if(estado_livro != "Regular"){
        emprestimo.livro_danificado = true;
        livro_danificado(emprestimo.livro->get_ISBN(), *usuario, acervo, estado_livro, emprestimo); //ele ja penaliza ou desativa a conta do usuario em questao
    }
}

//o devolver emprestimo do bibliotecario chama o de emprestimo, ai o de emprestimo tem q chamar o livro danificado, 
//la no devolver emprestimo tem q verificar se o livro esta na lista d livros do usuario ,da p pegar a lista assim: 
//std::list <Livro> lista_usuario = usuario.get_Lista_Livros_Usuario();
//colocar as opcoes de estado do livro como amassado, molhado, paginas faltando, inutilizavel, e aplicar penalidade d acordo c gravidade
void Bibliotecario::livro_danificado(std::string isbn, Usuario& usuario, Acervo_Livro& acervo, std::string estado_livro,
    Emprestimo& emprestimo){
    if(Validador::is_texto_valido(estado_livro) ==  false){
        throw std::invalid_argument("Erro: Estado do livro invalido");
        // return; //indicar q o estado livro n esta valido
    }

    const Livro* livro_existe = acervo.BuscarLivro(isbn);

    if(livro_existe != nullptr){ //!!!!!!!!!!!!!!!!!!!!!!!(tenho q verificar se o livro ta na lista do usuario ali)
        if(estado_livro == "Amassado"){ //teria q ter como o usuario selecionar alguma opcao(um switch dentro d um do while p se errar ;-;)
            // Emprestimo::criar_penalizacao(usuario); tem como fzr isso, ver se no Gerenciador ela n vai penalizar ele 2 vzs ao fzr isso aq
            Gerenciador_Emprestimo::penalizar_livro_danificado(usuario, emprestimo, estado_livro); //aplica penalizacao, mas como q tira? pode penalizar um usuario ja desativado?
            //definir qnt tempo e informar isso p usuario
        }
        else if(estado_livro == "Molhado"){
            Gerenciador_Emprestimo::penalizar_livro_danificado(usuario, emprestimo, estado_livro);
            //tempo maior q anterior um pouco
        }
        else if(estado_livro == "Paginas faltando"){
            Gerenciador_Emprestimo::penalizar_livro_danificado(usuario, emprestimo, estado_livro);
            //um bom tempo, dependendo
        }
        else if(estado_livro == "Inutilizavel"){
            Gerenciador_Emprestimo::penalizar_livro_danificado(usuario, emprestimo, estado_livro);
            bool era_ultimo = (livro_existe->get_quantidade_exemplares_total() == 1);
            // usuario.set_penalizado(true);
            // const Livro* livro_existe = acervo.BuscarLivro(livro.get_ISBN());
            acervo.DiminuirQtdExemplares(isbn, 1); //remove um livro do acervo, se puder pegar mais de um livro emprestado teria q ser um por vez ;-;
            usuario.set_conta_ativa(false); //desativa a conta dele pq estragou o livro td
            if(!era_ultimo){
                acervo.DiminuirQtdTotal(1); //se for o ultimo ja removeu da qtd total antes
            }

            // livro.set_quantidade_exemplares_total(livro.get_quantidade_exemplares_total()-1);
            // livro.set_quantidade_disponivel(livro.get_quantidade_disponivel()-1); 
            // acervo.InserirLivroAcervo(livro);
            //talvez remover o usuario da biblioteca? ja q ele fez eu remover um livro.. 
            //se for, tem q setar a atividade da conta da pessoa la 
        }
    }
}

std::string Bibliotecario::exibir_dados(){
    return "Nome: " + this->get_nome() + "\nId: " + std::to_string(this->get_id()) + "\nQuantidade pedidos realizados: " 
    + std::to_string(this->get_pedidos_realizados().size());
}

/*
ESTOU PRECISANDO P CONSEGUIR FAZER O BIBLIOTECARIO/DUVIDAS :
-como ficaria a questao de remover a penalizacao do usuario?? talvez em emprestimo qnd usuario solicitar um emprestimo novo 
verificar a data d fim da penalizacao d uma vez? e se ja tiver passado da data, despenalizar o usuario, mas teria q ser mais no
cmc da funcao, antes daquela parte q verifica se usuario ta penalizado p permitir o emprestimo. talvez essa funcao possa retornar
o emprestimo q foi criado p esse usuario? p ficar salvo no vetor d emprestimos do usuario e talvez no vetor geral d emprestimos
tbm???. talvez p desfazer a penalizacao, em emprestimo, ja q tem aplicar penalizacao, poderia remover tbm?? ai chamaria o set 
penalizacao do usuario, trocando a penalizacao p false;?
-q o acervo de pessoas tenha um set(conjunto la q n permite copias tbm) c os Usuarios, um get p q eu possa acessar eles do 
bibliotecario tbm, e um set caso precise remover algm usuario, se este for expulso; 
-o bibliotecario so q devolve os emprestimos ne? o usuario so levaria o livro e o bibliotecario q confirma devolucao, p isso
, precisava q emprestimo tivesse construtor, p identificar o processo d emprestar msm, tendo algum atributo de dono do 
emprestimo, q poderia ser um ponteiro p usuario(p saber d qm seria o emprestimo), esses emprestimos tinham q ficar 
em usuario tbm de alguma forma, talvez c algm vetor, ai poderia alterar o status do emprestimo la(por meio da classe emprestimo, q 
receberia como parametro tbm o vetor de emprestimos do usuario, e talvez ter algm id p emprestimo p facilitar p encontrar dps?), 
e tbm teria q ter uma lista de emprestimos geral p bibliotecario conseguir conferir se o emprestimo existe antes de devolver. 
Esse vetor geral precisaria d ser static, pois seria algo da classe e n dependeria d instancia, se quiser, ao chamar o pedir 
emprestimo vc poderia acrescentar tbm ao id do emprestimo teria q ser usando id++(o id do emprestimo tbm seria estatico)
-



////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
PERGUNTAR, dia 21/10
-em Acervo_Pessoas tem q adicionar um return nullptr no final do metodo d buscar usuario la, tava implicando q n retornar nada
, colocar p retornar por padrao nullptr se o id n for nenhum daqueles informados
//o devolver emprestimo precisa ter parametro p emprestimo(ver se o livro nele ta como &), estado livro p passar p livro
// danificado la, acervo(p remover algm livro se estado for inutilizavel, tem q ter livro c estado normal tbm, ne? ou seria
//melhor dentro de devolver emprestimo perguntar se o livro ta danificado, fzr loop p conseguir o q quer [s/n] e a partir disso
chamar ou n a funcao do bibliotecario de livro danificado informando o estado q o livro ta ali ou n

o q eu fiz p consertar os includes errados la:
-fiz foward declaration no usuario no hpp de livro e em gerenciador pedidos fiz o msm p funcionario
-no devolver livro emprestado acho q tem q verificar se o emprestimo antes tava ativo e se existia, e sobre a parte de 
livro danificado? tira?
-o acervo pessoas n deve remover o usuario dele, deve apenas desativar a conta usando o set_conta_ativa(), 

//dia 22/10:
-no emprestimo da leticia, ela ta alterando a qtd do livro diretamente, mas isso n alteraria la no acervo, teria q chamar a funcao
de buscar livro no acervo(p conferir se o livro ta no acervo msm, e se n tiver retornado nullptr tem q chamar a funcao q eu
adicionei la p AcrescentarQtdIndividual, ai passa a qtd(1 no caso) p devolver o livro(essa funcao msm ja altera la a qtd 
exemplares total daquele livro e acerta tbm a qtd de livros disponivel))
-se em usuario o arthur puder criar um metodo q procuraria se o livro informado ta na lista d livros do usuario, ficaria mais 
simples dps. acho q poderia ficar no validador, talvez?

dia 23/10:
-em acervo pessoas preciso q tenha como acessar os vetores la d alunos(extintos ne, vai mudar p usuarios), professores, 
bibliotecarios, ou ent ter a qtd de usuarios no acervo, e isso implicaria q teria q ter algm metodo p remover dessa qtd os 
usuarios q tao c a conta desativada, se n ficaria um numero q so cresce e n faria mto sentido pq os usuarios q tao c conta 
desativada temos q fingir q eles n existem. -> 
talvez, qnd desativar a conta d algm, ao fazer login, a pessoa tem q receber alguma notificacao falando q a conta dela foi 
desativada, acho q a funcao de criar penalizacao da leticia ja pd calcular o tempo dessa penalizacao, talvez teria q receber um 
parametro do motivo, q teria as opcoes de: atraso(n devolveu a tempo), e as de livro danificado ali, e dependendo da gravidade 
determinar qnt tempo o usuario ficaria penalizado 
*/