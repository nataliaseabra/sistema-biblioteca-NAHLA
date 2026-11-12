#include "../../include/Telas/TelaPedirLivro.hpp"
#include "raygui.h"
#include "raylib.h"
#include "Validador.hpp"
#include <string>
#include <cstring>

int TelaPedirLivro::ano = 0;
int TelaPedirLivro::qtd_total_exemplares = 0;
double TelaPedirLivro::preco = 0;
int TelaPedirLivro::quantidade_pedida = 0;
bool TelaPedirLivro::editando_titulo = false;
bool TelaPedirLivro::editando_autor = false;
bool TelaPedirLivro::editando_pais = false;
bool TelaPedirLivro::editando_editora = false;
bool TelaPedirLivro::editando_CDD = false;
bool TelaPedirLivro::editando_ISBN = false;
bool TelaPedirLivro::editando_livro = false;
bool TelaPedirLivro::editando_quantidade = false;
bool TelaPedirLivro::editando_ano = false;
bool TelaPedirLivro::editando_preco = false;
int TelaPedirLivro::id_pedido = 0; 
char TelaPedirLivro::titulo_digitado[100] = "";
char TelaPedirLivro::autor_digitado[100] = "";
char TelaPedirLivro::pais_digitado[50] = "";
char TelaPedirLivro::editora_digitada[50] = "";
char TelaPedirLivro::CDD_digitado[15] = "";
char TelaPedirLivro::ISBN_digitado[15] = "";
char TelaPedirLivro::ano_digitado[5] = ""; 
char TelaPedirLivro::quantidade_digitada[5] = "";
char TelaPedirLivro::preco_digitado[6] = ""; 
std::string TelaPedirLivro::mensagem_erro = "";
bool TelaPedirLivro::exibir_mensagem_erro = false;
bool TelaPedirLivro::mostrar_caixinha_confirmacao = false; //mudar aq!
bool TelaPedirLivro::confirmou = false;
double TelaPedirLivro::tempo_inicial = 0.0;
int TelaPedirLivro::quantidade_livro_pedido_no_acervo = 0;
bool TelaPedirLivro::pedido_realizado = false;
bool TelaPedirLivro::pedido_repetido = false;


// std::string titulo, std::string autor, std::string pais, std::string editora,
//      std::string ano_inf, std::string CDD, std::string ISBN, std::string quantidade_pedida_inf, std::string preco_inf
void TelaPedirLivro::temporizadorMensagens(double tempo_inicial, double tempo_exibir){
    if(GetTime() - tempo_inicial >= tempo_exibir){
        exibir_mensagem_erro = false;
    }
    else{
        exibir_mensagem_erro = true;
    }
}

//acredito q se chegou aq, o preco seria um doble, a qtd um int, ent posso converter
// bool TelaPedirLivro::is_pedido_ativo_repetido(Funcionario_Premium* funcionario_logado, std::string ISBN, std::string quantidade, std::string preco){ //ativo seria diferente de confluido, finalizado ou encerrado
//     // size_t parou1 = 0; //acho q ja tenho e ja convertido tbm ;-;
//     // double preco_convertido = std::stod(preco, &parou1);
//     // size_t parou2 = 0;
//     // double quantidade_convertida = std::stoi();
//     for(const auto& pedido: funcionario_logado->get_pedidos_realizados()){
//         if(pedido.status != "Concluido" && pedido.status != "Finalizado"  && pedido.status != "Encerrado"){
//             if(pedido.livro.get_ISBN() == ISBN && pedido.livro.get_preco_unitario() == preco && pedido.get_)
//         }
//     }
// }

//preciso q consiga pegar algm funcionario premium q fez o pedido la e conferir se ta td ok no pedido dele ne, se n repetiu, como?? 
bool TelaPedirLivro::is_pedido_ativo_repetido(Funcionario_Premium *funcionario_logado){ //calma, isso seria p conferir no vetor do proprio q logou, o problema vai estar em pedidos ;(
    for(const auto& pedido: funcionario_logado->get_pedidos_realizados()){
        if(pedido.status != "Concluido" && pedido.status != "Finalizado"  && pedido.status != "Encerrado"){
            if((pedido.livro.get_ISBN() == ISBN_digitado) && ((pedido.preco_total/pedido.quantidade) == preco) && (pedido.quantidade == quantidade_pedida)){
                pedido_repetido = true;
                mensagem_erro = "Este pedido já existe e está atualmente ativo, solicitação de compra não concluída";
                exibir_mensagem_erro = true;
                tempo_inicial = GetTime();
                return true; //basta ter um q ja pode parar ali msm
            }
        }
    }
    return false;
}

void TelaPedirLivro::LimparCampos(){
    memset(preco_digitado, 0, sizeof(preco_digitado));
    memset(quantidade_digitada, 0, sizeof(quantidade_digitada));
    memset(titulo_digitado, 0, sizeof(titulo_digitado));
    memset(autor_digitado, 0, sizeof(autor_digitado));
    memset(pais_digitado, 0, sizeof(pais_digitado));
    memset(editora_digitada, 0, sizeof(editora_digitada));
    memset(CDD_digitado, 0, sizeof(CDD_digitado));
    memset(ISBN_digitado, 0, sizeof(ISBN_digitado));
    memset(ano_digitado, 0, sizeof(ano_digitado));
}

void TelaPedirLivro::tentarSalvarPedido(Funcionario_Premium* funcionario_logado){
        if(!Validador::validar_dados(titulo_digitado, autor_digitado, pais_digitado, editora_digitada, ano, CDD_digitado, 
        ISBN_digitado, 0)){
            mensagem_erro = "Dados do livro inválidos, confira se não há campos em branco e se todos os elementos estão corretos";
            tempo_inicial = GetTime();
            exibir_mensagem_erro = true;
            return; //cancela a chamada da funcao
        }
            
        Livro livro_pedido(titulo_digitado, autor_digitado, pais_digitado, editora_digitada, ano, CDD_digitado, ISBN_digitado, 0);
        Acervo_Livro acervo;
        const Livro* livro_existe = acervo.BuscarLivro(livro_pedido.get_ISBN());
        if(livro_existe != nullptr && livro_existe != 0 && !confirmou){ //ja tem desse livro no acervo
            quantidade_livro_pedido_no_acervo = livro_existe->get_quantidade_exemplares_total(); //acho q acervo ja remove livro se exemplares chegar em 0
            mostrar_caixinha_confirmacao = true;
            return; //p n continuar se tiver e mostrar a caixinha
        }

            
        if(!Validador::validar_dados(livro_pedido, preco, quantidade_pedida)){
            mensagem_erro = "Dados inválidos para solicitar compra";
            tempo_inicial = GetTime();
            exibir_mensagem_erro = true;
            return;
        }
        int id_pedido = funcionario_logado->solicitar_compra_de_livros(livro_pedido, preco, quantidade_pedida, *funcionario_logado);
        if(id_pedido == -1){
            mensagem_erro = "Não foi possível solicitar a compra";
            tempo_inicial = GetTime();
            exibir_mensagem_erro = true;
        }
        else{
            mensagem_erro = "Pedido realizado com sucesso!"; //reaproveitando ;-;
            tempo_inicial = GetTime();
            pedido_realizado = true;
            exibir_mensagem_erro = true;
        }
           
}

void TelaPedirLivro::drawTelaPedirLivro(Telas* telaAtual, Funcionario_Premium* funcionario_logado){
    if(pedido_realizado){ //se pedido ja tiver sido feito trava td, menos o botao de voltar ;)
        // GuiSetState(STATE_DISABLED);
        LimparCampos();
        pedido_realizado = false;
    }
    //o q vai escrever, x, y, tamanho fonte em pixels, cor 
    DrawText("Solicitar compra de um livro", ajustarx(MeasureText("Solicitar compra de um livro", 30)), 35, 30, DARKBLUE); 
    //n sei se quer q deixa darkblue ou 
        //ent preto, talvez??
        // DrawText("Login:",(ajustarx(300) - MeasureText("Login:",20)) - 20, 260, 20, BLACK);
    DrawText("Preço do livro", ajustarx(695) - MeasureText("Preço do livro", 20), 105, 20, DARKGRAY);
    // rectangle(x, y, largura, altura)
    if(GuiTextBox((Rectangle){ajustarx(1000), 130, 1000, 40}, preco_digitado, 6, editando_preco)){
        editando_preco = !editando_preco; //p qnd clicar nele ne, fica igual interruptor p 
    }
   
    DrawText("Quantidade", ajustarx(765) - MeasureText("Quantidade", 20), 175, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){ajustarx(1000), 200, 1000, 40}, quantidade_digitada, 5, editando_quantidade)){
        editando_quantidade = !editando_quantidade; //esse vai p 150 no y, ta?? 
    }

    DrawText("Título", ajustarx(870) - MeasureText("Título", 20), 245, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){ajustarx(1000), 270, 1000, 40}, titulo_digitado, 100, editando_titulo)){
        editando_titulo = !editando_titulo;
    }

    DrawText("Autor", ajustarx(860) - MeasureText("Autor", 20), 315, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){ajustarx(1000), 340, 1000, 40}, autor_digitado, 100, editando_autor)){
        editando_autor = !editando_autor;
    }
    
    DrawText("País", ajustarx(895) - MeasureText("País", 20), 385, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){ajustarx(1000), 410, 1000, 40}, pais_digitado, 50, editando_pais)){
        editando_pais = !editando_pais;
    }

    DrawText("Editora", ajustarx(825) - MeasureText("Editora", 20), 455, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){ajustarx(1000), 480, 1000, 40}, editora_digitada, 50, editando_editora)){
        editando_editora = !editando_editora;
    }

    DrawText("CDD", ajustarx(900) - MeasureText("CDD", 20), 525, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){ajustarx(1000), 550, 1000, 40}, CDD_digitado, 15, editando_CDD)){
        editando_CDD = !editando_CDD;
    }

    DrawText("ISBN", ajustarx(885) - MeasureText("ISBN", 20), 595, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){ajustarx(1000), 620, 1000, 40}, ISBN_digitado, 15, editando_ISBN)){
        editando_ISBN = !editando_ISBN;
    }

    DrawText("Ano", ajustarx(910) - MeasureText("Ano", 20), 665, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){ajustarx(1000), 690, 1000, 40}, ano_digitado, 5, editando_ano)){
        editando_ano = !editando_ano;
    }

    if(GuiButton((Rectangle){ajustarx(-600), 760, 200, 40}, "Solicitar compra")){
        if(!Validador::is_inteiro(ano_digitado)){
            mensagem_erro = "Ano deve ser um número inteiro";
            tempo_inicial = GetTime();
            exibir_mensagem_erro = true;
        }
        else if(!Validador::is_ISBN(ISBN_digitado)){//se n for inteiro quero q fale o erro
            mensagem_erro = "ISBN invalido, deve conter apenas numeros";
            tempo_inicial = GetTime();
            exibir_mensagem_erro = true;
        }
        else if(Validador::is_inteiro(autor_digitado)){ //se for inteiro ta errado ;-;
            mensagem_erro = "Autor invalido, não deve conter apenas numeros";
            tempo_inicial = GetTime();
            exibir_mensagem_erro = true;
        }
        else if(Validador::is_inteiro(pais_digitado)){
            mensagem_erro = "País invalido, não deve conter apenas números";
            tempo_inicial = GetTime();
            exibir_mensagem_erro = true;
        }
        else if(!Validador::validar_dados(titulo_digitado, autor_digitado, pais_digitado, editora_digitada, ano, CDD_digitado, 
        ISBN_digitado, 0)){
            mensagem_erro = "Dados inseridos inválidos. Confira se todos os campos foram preenchidos";
            tempo_inicial = GetTime();
            exibir_mensagem_erro = true;        
        }
        else if(!Validador::is_inteiro(quantidade_digitada)){
            mensagem_erro = "A quantidade digitada deve ser um numero inteiro";
            tempo_inicial = GetTime();
            exibir_mensagem_erro = true;
        }
        else{
            std::string preco_ajustado = Validador::trocar_virgula_pra_ponto(preco_digitado);
            snprintf(preco_digitado, sizeof(preco_digitado), "%s", preco_ajustado.c_str());
            if(!Validador::is_double(preco_digitado)){
                mensagem_erro = "O preço deve ser um número real";
                tempo_inicial = GetTime();
                exibir_mensagem_erro = true;
            }
            else{ //se tiver td ok ate aq, passou, ent agr confere se ja existe e n ta repetido ali!
                    size_t parou1 = 0;
                    preco = std::stod(preco_digitado, &parou1);

                    size_t parou2 = 0;
                    ano = std::stoi(ano_digitado, &parou2);

                    size_t parou3 = 0;
                    quantidade_pedida = std::stoi(quantidade_digitada, &parou3);
                if(is_pedido_ativo_repetido(funcionario_logado)){
                    pedido_repetido = true;
                    return; //return ou ent coloco linha d baixo num else?? acho q da no msm???
                }
                tentarSalvarPedido(funcionario_logado); 
            }
        } 
    }
    
    // GuiSetState(STATE_NORMAL); //p poder clicar no botao de voltar

    if(GuiButton((Rectangle){ajustarx(1000), 760, 200, 40}, "Apagar dados")){
        LimparCampos();
        // GuiSetState(STATE_NORMAL);
        // pedido_realizado = false;
        // if(funcionario_logado){
              
        //     if(funcionario_logado->get_id()==12){
        //         opcaoMenu = 0;
        //         *telaAtual = TelaProfessor;
        //     }
        //     else if(funcionario_logado->get_id()==13){
        //         opcaoMenu = 0;
        //         *telaAtual = TelaBibliotecario;
        //     }
        // }
        // else{
        //     mensagem_erro = "Funcionario logado invalido"; //acho q nunca vai acontecer ;-;, posso tirar??
        //     tempo_inicial = GetTime();
        //     exibir_mensagem_erro = true;
        // }
    }

    if(mostrar_caixinha_confirmacao){ 
        GuiPanel((Rectangle){ajustarx(550), ajustary(380), 550, 380}, NULL);

        DrawText("ATENÇÃO", ajustarxModal(ajustarx(550), 550, MeasureText("ATENÇÃO", 25)), 390, 25, RED);
        //o q vai escrever, x, y, tamanho fonte em pixels, cor
        //esse textformat volta la nos primordios do c p poder colocar no lugar q quero p desenhar na tela
        DrawText(TextFormat("Já existem %d exemplares deste livro.", quantidade_livro_pedido_no_acervo), 775, 450, 20, DARKGRAY);
        DrawText("Deseja prosseguir com a compra?", 800, 500, 20, DARKGRAY);

        //GuiButton((Rectangle){ajustarx(-600), 760, 200, 40}, "Solicitar compra"
        if(GuiButton((Rectangle){750, 650, 100, 40}, "Sim")){
            confirmou = true; //ativa p n chamar dnv caixinha
            mostrar_caixinha_confirmacao = false;
            tentarSalvarPedido(funcionario_logado);
            confirmou = false; //desativa tbm
        }

        if(GuiButton((Rectangle){1070, 650, 100, 40}, "Não")){
            mostrar_caixinha_confirmacao = false;
        }
    }

    if(exibir_mensagem_erro){
        if(mensagem_erro == "Pedido realizado com sucesso!"){
            temporizadorMensagens(tempo_inicial, 4);
            DrawText(mensagem_erro.c_str(), ajustarx(MeasureText(mensagem_erro.c_str(), 25)), 810, 25, DARKGREEN);
        }
        else{
            temporizadorMensagens(tempo_inicial, 4);
            DrawText(mensagem_erro.c_str(), ajustarx(MeasureText(mensagem_erro.c_str(), 25)), 810, 25, RED); //p conseguir converter string em algo q raylib consiga ler 
        }
    }
}