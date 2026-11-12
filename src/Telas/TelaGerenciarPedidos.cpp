#include "TelaGerenciarPedidos.hpp"
#include "raygui.h"
#include "raylib.h"
#include <stdexcept>
#include <vector>

std::string TelaGerenciarPedidos::mensagem = "";
std::string TelaGerenciarPedidos::mensagem_erro = "";
bool TelaGerenciarPedidos::exibir_mensagem_erro = false;
bool TelaGerenciarPedidos::exibir_mensagem = false;
double TelaGerenciarPedidos::tempo_inicial = 0.0;
int TelaGerenciarPedidos::opcao_botao = 0;
bool TelaGerenciarPedidos::mostrar_caixinha_status = false;
int TelaGerenciarPedidos::id_pedido_selecionado = -1;
std::string TelaGerenciarPedidos::titulo_pedido_selecionado = "";
int TelaGerenciarPedidos::opcao_novo_status = 0; 


void TelaGerenciarPedidos::sincronizar_dono(const SolicitacaoCompra& global){ //pra conseguir manter o vetor do dono atualizado
    if(global.dono_pedido == nullptr){
        return;
    }
    for(auto& p : global.dono_pedido->set_pedidos_realizados()){
        if(p.id_pedido == global.id_pedido){
            p.status = global.status;
            p.motivo_pedido_recusado = global.motivo_pedido_recusado;
            p.motivo_pedido_nao_concluido = global.motivo_pedido_nao_concluido;
            p.ja_catalogado = global.ja_catalogado;
        }
    }
}

void TelaGerenciarPedidos::tentar_gerar_status(SolicitacaoCompra& pedido){
    std::vector<SolicitacaoCompra>& pedidos_globais = Gerenciador_Pedidos::get_pedidos_globais_modificavel();
    try{
        Gerenciador_Pedidos::gerar_status_pedido(pedido.id_pedido, pedidos_globais);
        int indice = Gerenciador_Pedidos::obter_indice_pelo_id(pedido.id_pedido, pedidos_globais);
        sincronizar_dono(pedidos_globais[indice]);
        mensagem = "Status do pedido gerado";
        exibir_mensagem = true;
        tempo_inicial = GetTime();
    }
    catch(std::runtime_error &e){
        mensagem_erro = e.what();
        tempo_inicial = GetTime();
        exibir_mensagem_erro = true;
    }
    catch(std::exception &e){
        mensagem_erro = e.what();
        tempo_inicial = GetTime();
        exibir_mensagem_erro = true;
    }   
}

void TelaGerenciarPedidos::tentar_atualizar_status(int id_pedido, std::string novo_status, Bibliotecario* bibliotecario_logado, Acervo_Livro& acervoLivro){
    std::vector<SolicitacaoCompra>& pedidos_globais = Gerenciador_Pedidos::get_pedidos_globais_modificavel();
    int indice = Gerenciador_Pedidos::obter_indice_pelo_id(id_pedido, pedidos_globais);
    if(indice == -1){
        mensagem_erro = "Pedido não encontrado";
        exibir_mensagem = true;
        tempo_inicial = GetTime();
        return;
    }
    Funcionario_Premium* dono_pedido = pedidos_globais[indice].dono_pedido;
    if(dono_pedido == nullptr){
        mensagem_erro = "Dono do pedido inválido";
        exibir_mensagem_erro = true;
        tempo_inicial = GetTime();
        return;
    }
    try{
        Gerenciador_Pedidos::atualizar_status_pedido(id_pedido, novo_status, pedidos_globais);

        if(novo_status == "Encerrado"){ //tenho q concluir d uma vez pq nunca vao chegar no catalogar e
            // ainda preciso do motivo ali do pedido n ter sido concluido
            Livro livro = pedidos_globais[indice].livro;
            bibliotecario_logado->concluir_pedido(id_pedido, pedidos_globais[indice].livro, acervoLivro, pedidos_globais);
        }
        sincronizar_dono(pedidos_globais[indice]);
        mensagem = "Pedido atualizado";
        tempo_inicial = GetTime();
        exibir_mensagem = true;
        mostrar_caixinha_status = false;
    }
    catch(std::runtime_error &e){
        mensagem_erro = e.what();
        exibir_mensagem_erro = true;
        tempo_inicial = GetTime();
    }
    catch(std::exception &e){
        mensagem_erro = e.what();
        exibir_mensagem_erro = true;
        tempo_inicial = GetTime();
    }
}


void TelaGerenciarPedidos::desenhar_pedidos(std::string status, Acervo_Livro& acervoLivro, Bibliotecario* bibliotecario_logado){
    std::vector<SolicitacaoCompra>& pedidos = Gerenciador_Pedidos::get_pedidos_globais_modificavel();
    bool tem_pedido = false;
    float x = 305;
    float y = 230; //tava 190!!!
    float largura = GetScreenWidth() - x - 30;
    float altura = 105;

    for(SolicitacaoCompra& pedido: pedidos){
        if(pedido.status != status){
            continue;
        }
        tem_pedido = true;
        DrawRectangle(x, y, largura, altura, LIGHTGRAY); //ver a corzinha la ;-;
        DrawText(TextFormat("%d. %s", pedido.id_pedido, pedido.livro.get_titulo().c_str()), x + 20, y + 12, 22, DARKGRAY);
        DrawText(TextFormat("Autor: %s", pedido.livro.get_autor().c_str()), x + 20, y + 45, 18, DARKGRAY);
        
        std::string nome_dono_pedido = "";
        if(pedido.dono_pedido != nullptr){
            nome_dono_pedido = pedido.dono_pedido->get_nome();
        } 
        DrawText(TextFormat("Quantidade: %d   |   Dono do pedido: %s", pedido.quantidade, nome_dono_pedido.c_str()), x + 20, y + 72, 16, DARKGRAY);

        float bx = x + largura - 10;
        float by = y + (altura - 40) / 2;
        if(status == "Pendente"){
            if(GuiButton((Rectangle){bx-180, by, 180, 40}, "Gerar status")){
                tentar_gerar_status(pedido);
            }
        }
        else if(status == "Aprovado"){
            if(GuiButton((Rectangle){bx-180, by, 180, 40}, "Atualizar status")){
                // tentar_atualizar_status(pedido, "Concluido", bibliotecario_logado, acervoLivro);
                id_pedido_selecionado = pedido.id_pedido;
                titulo_pedido_selecionado = pedido.livro.get_titulo();
                opcao_novo_status = 0;
                mostrar_caixinha_status = true; //vai chamar a funcao so qnd clicar no confirmar dessa caixinha dali de baixo
            }
            // if(GuiButton((Rectangle){x+730, y+25, 150, 40}, "Nao chegou")){
            //     tentar_atualizar_status(pedido, "Encerrado", bibliotecario_logado, acervoLivro);

            // }
        }
        else if(status == "Recusado"){
            if(GuiButton((Rectangle){bx-180, by, 180, 40}, "Finalizar")){
                tentar_atualizar_status(pedido.id_pedido, "", bibliotecario_logado, acervoLivro);
            }
        }
        y+=altura+15;
        if(y+90> GetScreenHeight()){ // p  poder parar qnd encher tela
            break;
        }
    }
    if(!tem_pedido){
        DrawText("Não há pedidos com esse status", x, 240, 20, DARKGRAY);
    }
}


void TelaGerenciarPedidos::drawTelaGerenciarPedidos(Telas* telaAtual, Bibliotecario* bibliotecario, Acervo_Livro& acervoLivro, Acervo_Pessoas& acervoPessoas){
    if(mostrar_caixinha_status){
        GuiSetState(STATE_DISABLED);
    }
    desenharMenuBibliotecario(telaAtual, acervoLivro);
    if(opcaoMenu != 7){
        GuiSetState(STATE_NORMAL);
        return;
    }

    DrawText("Gerenciar Pedidos", ajustarConteudoX(MeasureText("Gerenciar Pedidos", 30)), 100, 30, DARKBLUE); 

    GuiToggleGroup((Rectangle){280, 165, 545, 45}, "Pendentes;Aprovados;Recusados", &opcao_botao);

    switch(opcao_botao){
        case 0: 
            desenhar_pedidos("Pendente", acervoLivro, bibliotecario);
            break;
        case 1:
            desenhar_pedidos("Aprovado", acervoLivro, bibliotecario);
            break;
        case 2:
            desenhar_pedidos("Recusado", acervoLivro, bibliotecario);
            break;
        default:
            break;
    }

    GuiSetState(STATE_NORMAL);
    if(mostrar_caixinha_status){
        float px = ajustarConteudoX(520);
        float py = ajustary(300);

        GuiPanel((Rectangle){px, py, 520, 300}, NULL);
        DrawText("Atualizar status", ajustarxModal(px, 520, MeasureText("Atualizar status", 25)), py + 20, 25, DARKBLUE);
        DrawText(titulo_pedido_selecionado.c_str(), px + 30, py + 70, 20, DARKGRAY);

        DrawText("O pedido chegou?", px + 30, py + 115, 18, DARKGRAY);
        GuiToggleGroup((Rectangle){px + 30, py + 145, 225, 40}, "Concluido;Encerrado", &opcao_novo_status);

        if(GuiButton((Rectangle){px + 170, py + 230, 150, 40}, "Cancelar")){
            mostrar_caixinha_status = false;
        }
        if(GuiButton((Rectangle){px + 340, py + 230, 150, 40}, "Confirmar")){
            std::string novo_status = (opcao_novo_status == 0) ? "Concluido" : "Encerrado";
            tentar_atualizar_status(id_pedido_selecionado, novo_status, bibliotecario, acervoLivro);
        }
    }

    if(exibir_mensagem_erro){
        if(GetTime() - tempo_inicial >= 4){
            exibir_mensagem_erro = false;
        }
        else{
            DrawText(mensagem_erro.c_str(), ajustarConteudoX(MeasureText(mensagem_erro.c_str(), 22)), GetScreenHeight() - 60, 22, RED);
        }
    }

    if(exibir_mensagem){
        if(GetTime() - tempo_inicial >= 4){
            exibir_mensagem = false;
        }
        else{
            DrawText(mensagem.c_str(), ajustarConteudoX(MeasureText(mensagem.c_str(), 22)), GetScreenHeight() - 60, 22, DARKGREEN);
        }
    }
}