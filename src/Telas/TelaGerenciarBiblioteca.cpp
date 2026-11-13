#include "TelaGerenciarBiblioteca.hpp"
#include "raylib.h"
#include "raygui.h"
#include "Validador.hpp"
#include "TelaPedirLivro.hpp"
#include "Gerenciador_Pedidos.hpp"
#include "stdexcept"
#include "TelaLogin.hpp"
#include "Gerenciador_Pedidos.hpp"
#include "Conexao_bd.hpp"
#include <cstring>

std::string TelaGerenciarBiblioteca::mensagem_erro = "";
std::string TelaGerenciarBiblioteca::mensagem = "";
bool TelaGerenciarBiblioteca::exibir_mensagem_erro = false;
bool TelaGerenciarBiblioteca::exibir_mensagem = false;
double TelaGerenciarBiblioteca::tempo_inicial = 0.0;
int TelaGerenciarBiblioteca::opcao_botao = 0;
bool TelaGerenciarBiblioteca::mostrar_caixinha_catalogar = false;
int TelaGerenciarBiblioteca::id_pedido_selecionado = -1; //padrao ;-;
std::string TelaGerenciarBiblioteca::titulo_pedido_selecionado = "";
char TelaGerenciarBiblioteca::capa_digitada[80] = "";
char TelaGerenciarBiblioteca::sinopse_digitada[500] = "";
bool TelaGerenciarBiblioteca::editando_capa = false;
bool TelaGerenciarBiblioteca::editando_sinopse = false;
char TelaGerenciarBiblioteca::isbn_digitado[14] = "";
bool TelaGerenciarBiblioteca::editando_isbn = false;
bool TelaGerenciarBiblioteca::mostrar_caixinha_estoque = false;
std::string TelaGerenciarBiblioteca::titulo_estoque = "";
int TelaGerenciarBiblioteca::quantidade_estoque = 0;
char TelaGerenciarBiblioteca::id[3] = "";
char TelaGerenciarBiblioteca::login[11] = "";
bool TelaGerenciarBiblioteca::editando_id = false;
bool TelaGerenciarBiblioteca::editando_login = false;
bool TelaGerenciarBiblioteca::mostrar_caixinha_usuario = false;
int TelaGerenciarBiblioteca::id_usuario_encontrado = 0;
std::string TelaGerenciarBiblioteca::login_usuario_encontrado = "";
std::string TelaGerenciarBiblioteca::nome_usuario_encontrado = "";
std::string TelaGerenciarBiblioteca::nome = "";
char TelaGerenciarBiblioteca::isbn_remover[14] = "";
char TelaGerenciarBiblioteca::qtd_remover_digitada[5] = "";
bool TelaGerenciarBiblioteca::editando_isbn_remover = false;
bool TelaGerenciarBiblioteca::editando_qtd_remover = false;
bool TelaGerenciarBiblioteca::mostrar_caixinha_remover = false;
bool TelaGerenciarBiblioteca::remover_completo = false;
std::string TelaGerenciarBiblioteca::titulo_remover = "";
int TelaGerenciarBiblioteca::quantidade_remover = 0;
int TelaGerenciarBiblioteca::qtd_a_remover = 0;

void TelaGerenciarBiblioteca::desenhar_catalogar(Acervo_Livro& acervoLivro, Bibliotecario* bibliotecario_logado){
    DrawText("Pedidos prontos para catalogar", ajustarConteudoX(MeasureText("Pedidos prontos para catalogar", 25)), 130, 25, DARKBLUE);
    auto& pedidos = Gerenciador_Pedidos::get_pedidos_globais();
    bool tem_pedido = false;
    float x = ajustarConteudoX(900); //tem q ficar como float se n enche de warning por causa disso ;-;
    float y = 190;
    for(auto& pedido: pedidos){ //cmc desenhar os pedidos q estao concluidos ;-;
        if(pedido.status != "Concluido" || pedido.ja_catalogado){
            continue;
        }
        tem_pedido = true; //p conseguir saber se desenho alguma coisa ou n
        DrawRectangle(x, y, 900, 90, WHITE);
        DrawText(pedido.livro.get_titulo().c_str(), x+20, y+15, 22, DARKGRAY);
        DrawText(TextFormat("ISBN: %s   |   Quantidade: %d", pedido.livro.get_ISBN().c_str(), pedido.quantidade), x + 20, y + 50, 18, DARKGRAY);
        if(GuiButton((Rectangle){x + 750, y + 25, 130, 40}, "Catalogar")){
            id_pedido_selecionado = pedido.id_pedido;
            titulo_pedido_selecionado = pedido.livro.get_titulo();
            capa_digitada[0] = '\0';
            sinopse_digitada[0] = '\0';
            editando_capa = false;
            editando_sinopse = false;
            mostrar_caixinha_catalogar = true; //quem chama o catalogar de vdd e o botao "Confirmar" da caixinha
        }
        y += 105; //p ir pulando p baixo a cada for
        if(y + 90 > GetScreenHeight()){ //so vai mostrar enqnt couber na tela
            break;
        }
    }
    if(!tem_pedido){
        DrawText("Não tem pedidos para catalogar", x, 200, 20, GRAY);
    }
}


void TelaGerenciarBiblioteca::tentar_catalogar(Acervo_Livro& acervoLivro, Bibliotecario* bibliotecario_logado){
    if(bibliotecario_logado == nullptr){
        return;
    }
    if(capa_digitada[0] != '\0' && !FileExists(capa_digitada)){ //capa e opcional, mas se digitar tem q existir
        mensagem_erro = "Caminho da capa errado";
        memset(capa_digitada, 0, sizeof(capa_digitada)); //p limpar ali o valor
        tempo_inicial = GetTime();
        exibir_mensagem_erro = true;
        return;
    }

    auto& pedidos = Gerenciador_Pedidos::get_pedidos_globais();
    for(auto& pedido: pedidos){
        if(pedido.id_pedido != id_pedido_selecionado){ 
            continue;
        }

        Livro livro = pedido.livro;
        livro.set_capa(capa_digitada);
        livro.set_sinopse(sinopse_digitada);

        try{
            bibliotecario_logado->catalogar_livro(pedido.id_pedido, acervoLivro, livro);
            mensagem = "Livro foi catalogado";
            tempo_inicial = GetTime();
            exibir_mensagem = true;
            mostrar_caixinha_catalogar = false;
        }
        catch(std::invalid_argument &e){
            mensagem_erro = e.what();
            tempo_inicial = GetTime();
            exibir_mensagem_erro = true;
        }
        catch(std::runtime_error &e){ //tem uns 3 difs q vao cair aq ;-;
            mensagem_erro = e.what();
            tempo_inicial = GetTime();
            exibir_mensagem_erro = true;
        }
        catch(std::out_of_range &e){
            mensagem_erro = e.what();
            tempo_inicial = GetTime();
            exibir_mensagem_erro = true;
        }
        return;
    }        
}


// void TelaGerenciarBiblioteca::desenhar_concluir(){} //morreu ne ;-
void TelaGerenciarBiblioteca::desenhar_consultar_estoque(Acervo_Livro& acervolivro, Bibliotecario* bibliotecario_logado){
    float x = ajustarConteudoX(700);

    DrawText("Digite o ISBN do livro que deseja conferir o estoque:", x, 160, 22, DARKGRAY);

    if(GuiTextBox((Rectangle){x, 200, 520, 40}, isbn_digitado, sizeof(isbn_digitado), editando_isbn)){
        editando_isbn = !editando_isbn;
    }

    if(GuiButton((Rectangle){x + 540, 200, 160, 40}, "Consultar")){
        if(!Validador::is_ISBN(isbn_digitado)){
            mensagem_erro = "Digite um ISBN válido (apenas números)";
            tempo_inicial = GetTime();
            exibir_mensagem_erro = true;
        }
        else{
            const Livro* livro = acervolivro.BuscarLivro(isbn_digitado);
            if(livro == nullptr){
                mensagem_erro = "Livro não encontrado no acervo";
                tempo_inicial = GetTime();
                exibir_mensagem_erro = true;
            }
            else{
                titulo_estoque = livro->get_titulo(); //copia os valores, n guarda o ponteiro
                quantidade_estoque = livro->get_quantidade_exemplares_total();
                editando_isbn = false;
                mostrar_caixinha_estoque = true;
            }
        }
    }
}


void TelaGerenciarBiblioteca::desenhar_buscar_usuario(Bibliotecario* bibliotecario_logado, Acervo_Pessoas& acervoPessoas){
    DrawText("Insira o id e o login do usuário para procurá-lo", ajustarConteudoX(MeasureText("Insira o id e o login do usuário para procurá-lo", 22)), 140, 22, DARKGRAY);

    float x = ajustarConteudoX(500);

    DrawText("ID", x, 200, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){x, 230, 500, 40}, id, 3, editando_id)){
        editando_id = !editando_id;
    }

    DrawText("Login", x, 290, 20, DARKGRAY);
    if(GuiTextBox((Rectangle){x, 320, 500, 40}, login, 11, editando_login)){
        editando_login = !editando_login;
    }

    if(GuiButton((Rectangle){x, 390, 200, 40}, "Buscar")){
        if(!Validador::is_inteiro(id) || login[0] == '\0'){
            mensagem_erro = "Preencha o ID (número inteiro) e o login";
            tempo_inicial = GetTime();
            exibir_mensagem_erro = true;
        }
        else{
            int id_digitado = std::atoi(id);
            const Usuario* usuario = acervoPessoas.buscarUsuario(login, id_digitado);
            if(usuario == nullptr){
                mensagem_erro = "Usuário não encontrado";
                tempo_inicial = GetTime();
                exibir_mensagem_erro = true;
            }
            else{
                id_usuario_encontrado = usuario->get_id();
                login_usuario_encontrado = login;
                nome_usuario_encontrado = usuario->get_nome();
                //ADAPTAR: se quiser mostrar mais coisa (nome, tipo...), copia aq p uma string estatica
                editando_id = false;
                editando_login = false;
                mostrar_caixinha_usuario = true;
            }
        }
    }
}


void TelaGerenciarBiblioteca::desenhar_remover(Acervo_Livro& acervoLivro){
    if(mostrar_caixinha_catalogar || mostrar_caixinha_estoque || mostrar_caixinha_usuario || mostrar_caixinha_remover){
        GuiSetState(STATE_DISABLED);
    }
    float x = ajustarConteudoX(700);

    DrawText("Digite o ISBN do livro:", x, 160, 22, DARKGRAY);
    if(GuiTextBox((Rectangle){x, 195, 520, 40}, isbn_remover, sizeof(isbn_remover), editando_isbn_remover)){
        editando_isbn_remover = !editando_isbn_remover;
    }

    DrawText("Quantidade a remover (so para remover quantidade):", x, 255, 22, DARKGRAY);
    if(GuiTextBox((Rectangle){x, 290, 200, 40}, qtd_remover_digitada, sizeof(qtd_remover_digitada), editando_qtd_remover)){
        editando_qtd_remover = !editando_qtd_remover;
    }

    bool clicou_qtd = GuiButton((Rectangle){x, 360, 250, 40}, "Remover quantidade");
    bool clicou_completo = GuiButton((Rectangle){x + 270, 360, 250, 40}, "Remover livro completo");

    if(!clicou_qtd && !clicou_completo){
        return;
    }

    if(!Validador::is_ISBN(isbn_remover)){ 
        mensagem_erro = "Digite um ISBN válido (apenas números)";
        tempo_inicial = GetTime();
        exibir_mensagem_erro = true;
        return;
    }
    const Livro* livro = acervoLivro.BuscarLivro(isbn_remover);
    if(livro == nullptr){
        mensagem_erro = "Livro não encontrado no acervo";
        tempo_inicial = GetTime();
        exibir_mensagem_erro = true;
        return;
    }

    if(clicou_qtd){
        if(!Validador::is_inteiro(qtd_remover_digitada) || std::atoi(qtd_remover_digitada) <= 0){
            mensagem_erro = "Digite uma quantidade inteira maior que zero";
            tempo_inicial = GetTime();
            exibir_mensagem_erro = true;
            return;
        }
        qtd_a_remover = std::atoi(qtd_remover_digitada);
        if(qtd_a_remover > livro->get_quantidade_disponivel()){
            mensagem_erro = "Só dá para remover exemplares disponíveis (há emprestados)";
            tempo_inicial = GetTime();
            exibir_mensagem_erro = true;
            return;
        }
    }

    titulo_remover = livro->get_titulo(); 
    quantidade_remover = livro->get_quantidade_exemplares_total();
    remover_completo = clicou_completo;
    editando_isbn_remover = false;
    editando_qtd_remover = false;
    mostrar_caixinha_remover = true; 
}

void TelaGerenciarBiblioteca::tentar_remover(Acervo_Livro& acervoLivro, Bibliotecario* bibliotecario_logado){
    if(bibliotecario_logado == nullptr){
        return;
    }
    try{
        const Livro* existe = acervoLivro.BuscarLivro(isbn_remover);
        if(existe == nullptr){
            throw std::invalid_argument("Livro nao encontrado no acervo");
        }
        Livro copia = *existe; 
        bool completo = remover_completo || (qtd_a_remover == copia.get_quantidade_exemplares_total());

        if(completo){
            if(copia.get_quantidade_disponivel() != copia.get_quantidade_exemplares_total()){
                throw std::runtime_error("Ha exemplares emprestados, nao e possivel remover o livro");
            }
            if(copia.atualizar_lista_espera() > 0){ 
                throw std::runtime_error("Ha usuarios na lista de espera deste livro, nao e possivel remover");
            }
            acervoLivro.DiminuirQtdExemplares(isbn_remover, copia.get_quantidade_exemplares_total()); 
            Conexao_bd::removerlivro(copia);
            mensagem = "Livro removido do acervo";
        }
        else{
            if(qtd_a_remover > copia.get_quantidade_disponivel()){
                throw std::runtime_error("So e possivel remover exemplares disponiveis");
            }
            acervoLivro.DiminuirQtdDisponivel(isbn_remover, qtd_a_remover); 
            acervoLivro.DiminuirQtdExemplares(isbn_remover, qtd_a_remover);
            acervoLivro.DiminuirQtdTotal(qtd_a_remover); 
            mensagem = "Exemplares removidos do acervo";
        }
        tempo_inicial = GetTime();
        exibir_mensagem = true;
        memset(isbn_remover, 0, sizeof(isbn_remover));
        memset(qtd_remover_digitada, 0, sizeof(qtd_remover_digitada));
    }
    catch(std::exception &e){ //invalid_argument, runtime_error e out_of_range
        mensagem_erro = e.what();
        tempo_inicial = GetTime();
        exibir_mensagem_erro = true;
    }
    mostrar_caixinha_remover = false;
}



void TelaGerenciarBiblioteca::drawTelaGerenciarBiblioteca(Telas* telaAtual, Bibliotecario* bibliotecario_logado, 
    Acervo_Livro& acervoLivro, Acervo_Pessoas& acervoPessoas){
    if(mostrar_caixinha_catalogar || mostrar_caixinha_estoque || mostrar_caixinha_usuario){ //c alguma caixinha aberta trava resto 
        GuiSetState(STATE_DISABLED);
    }

    desenharMenuBibliotecario(telaAtual, acervoLivro);
    if(opcaoMenu != 6){ 
        GuiSetState(STATE_NORMAL);
        return;
    }


    GuiToggleGroup((Rectangle){280, 70, 410, 45}, "Catalogar;Consultar estoque;Buscar Usuario;Remover Livro", &opcao_botao);
    // GuiToggleGroup((Rectangle){280, 70, 350, 45}, "Catalogar;Consultar estoque;Buscar Usuario;Remover do acervo", &opcao_botao);
    switch(opcao_botao){
        case 0: 
            desenhar_catalogar(acervoLivro, bibliotecario_logado);
            break;
        case 1: 
            desenhar_consultar_estoque(acervoLivro, bibliotecario_logado);
            break;
        case 2:
            desenhar_buscar_usuario(bibliotecario_logado, acervoPessoas); 
            break;
        case 3:
            desenhar_remover(acervoLivro);
            break;
        default:
            break;
    }

    GuiSetState(STATE_NORMAL);

    if(mostrar_caixinha_catalogar){
        float px = ajustarConteudoX(700);
        float py = ajustary(560);

        GuiPanel((Rectangle){px, py, 700, 560}, NULL);
        DrawText("Catalogar livro", ajustarxModal(px, 700, MeasureText("Catalogar livro", 25)), py + 20, 25, DARKBLUE);
        DrawText(titulo_pedido_selecionado.c_str(), px + 30, py + 65, 20, BLACK);

        DrawText("Caminho da capa (opcional)", px + 30, py + 105, 18, DARKGRAY);
        if(GuiTextBox((Rectangle){px + 30, py + 130, 640, 40}, capa_digitada, 80, editando_capa)){
            editando_capa = !editando_capa;
        }

        DrawText("Sinopse", px + 30, py + 190, 18, DARKGRAY);
        if(GuiTextBox((Rectangle){px + 30, py + 215, 640, 230}, sinopse_digitada, 500, editando_sinopse)){
            editando_sinopse = !editando_sinopse;
        }

        if(GuiButton((Rectangle){px + 350, py + 490, 150, 40}, "Cancelar")){
            mostrar_caixinha_catalogar = false;
        }
        if(GuiButton((Rectangle){px + 520, py + 490, 150, 40}, "Confirmar")){
            tentar_catalogar(acervoLivro, bibliotecario_logado);
        }
    }
    else if(mostrar_caixinha_estoque){
        float px = ajustarConteudoX(520);
        float py = ajustary(300);

        GuiPanel((Rectangle){px, py, 520, 300}, NULL);
        DrawText("Estoque", ajustarxModal(px, 520, MeasureText("Estoque", 25)), py + 20, 25, DARKBLUE);
        DrawText(titulo_estoque.c_str(), px + 30, py + 80, 22, BLACK);
        DrawText(TextFormat("Exemplares no acervo: %d", quantidade_estoque), px + 30, py + 130, 20, DARKGRAY);

        if(GuiButton((Rectangle){px + 340, py + 230, 150, 40}, "Fechar")){
            mostrar_caixinha_estoque = false;
        }
    }
    else if(mostrar_caixinha_usuario){
        float px = ajustarConteudoX(520);
        float py = ajustary(300);

        GuiPanel((Rectangle){px, py, 520, 300}, NULL);
        DrawText("Usuário encontrado", ajustarxModal(px, 520, MeasureText("Usuário encontrado", 25)), py + 20, 25, DARKBLUE);
        DrawText(TextFormat("ID: %d", id_usuario_encontrado), px + 30, py + 80, 20, DARKGRAY);
        DrawText(TextFormat("Login: %s", login_usuario_encontrado.c_str()), px + 30, py + 120, 20, DARKGRAY);
        DrawText(TextFormat("Nome: %s", nome_usuario_encontrado.c_str()), px + 30, py + 160, 20, DARKGRAY);

        if(GuiButton((Rectangle){px + 340, py + 230, 150, 40}, "Fechar")){
            mostrar_caixinha_usuario = false;
        }
    }
    else if(mostrar_caixinha_remover){
        float px = ajustarConteudoX(520);
        float py = ajustary(300);

        GuiPanel((Rectangle){px, py, 520, 300}, NULL);
        DrawText("Remover do acervo", ajustarxModal(px, 520, MeasureText("Remover do acervo", 25)), py + 20, 25, DARKBLUE);
        DrawText(titulo_remover.c_str(), px + 30, py + 80, 22, DARKGRAY);
        if(remover_completo){
            DrawText(TextFormat("Serão removidos todos os %d exemplares.", quantidade_remover), px + 30, py + 130, 18, DARKGRAY);
        }
        else{
            DrawText(TextFormat("Serão removidos %d de %d exemplares.", qtd_a_remover, quantidade_remover), px + 30, py + 130, 18, DARKGRAY);
        }
        DrawText("Essa ação não pode ser desfeita.", px + 30, py + 160, 18, DARKGRAY);

        if(GuiButton((Rectangle){px + 170, py + 230, 150, 40}, "Cancelar")){
            mostrar_caixinha_remover = false;
        }
        if(GuiButton((Rectangle){px + 340, py + 230, 150, 40}, "Confirmar")){
            tentar_remover(acervoLivro, bibliotecario_logado);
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