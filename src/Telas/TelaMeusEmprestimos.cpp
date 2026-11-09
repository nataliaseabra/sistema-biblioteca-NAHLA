#include "TelaMeusEmprestimos.hpp"
#include "Validador.hpp"
#include "Acervo_Livro.hpp"
#include "raygui.h"
#include "raylib.h"
#include <chrono>
#include <stdexcept>
#include <vector>
#include <ctime>
#include <string>

typedef std::chrono::system_clock::time_point Data;

bool TelaMeusEmprestimos::confirmando_renovacao = false;
int TelaMeusEmprestimos::id_renovacao_pendente = 0;
std::string TelaMeusEmprestimos::aviso_texto = "";
bool TelaMeusEmprestimos::aviso_erro = false;
double TelaMeusEmprestimos::aviso_tempo = 0.0;
bool TelaMeusEmprestimos::confirmando_devolucao = false;
int TelaMeusEmprestimos::id_devolucao_pendente = 0;

static std::string texto_data(Data data){
    std::time_t t = std::chrono::system_clock::to_time_t(data);   // instante -> segundos desde 1970
    std::tm* info = std::localtime(&t);                           // segundos -> dia, mês, ano

    std::string dia = std::to_string(info->tm_mday);
    std::string mes = std::to_string(info->tm_mon + 1);           // tm_mon vai de 0 a 11
    std::string ano = std::to_string(info->tm_year + 1900);       // tm_year conta a partir de 1900

    if(dia.size() < 2){
        dia = "0" + dia;
    }
    if(mes.size() < 2){
        mes = "0" + mes;
    }

    return dia + "/" + mes + "/" + ano;
}

static std::string get_titulo_do_livro(const Emprestimo& emprestimo, const Acervo_Livro& acervo, bool& encontrado){
    const Livro* livro = acervo.BuscarLivro(emprestimo.isbn);
    if(livro == nullptr){
        encontrado = false;
        return " (Erro: esse livro está fora do acervo)";
    }
    encontrado = true;
    return livro->get_titulo();
}
 
void TelaMeusEmprestimos::mostrar_aviso(const std::string& texto, bool erro){
    aviso_texto = texto;
    aviso_erro = erro;
    aviso_tempo = GetTime();
}
 
void TelaMeusEmprestimos::renovar(int id_emprestimo){
    Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id_emprestimo);
    if(emprestimo == nullptr){
        mostrar_aviso("Empréstimo não encontrado.", true);
        return;
    }
 
    Acervo_Livro acervo;

    if(acervo.BuscarLivro(emprestimo->isbn) == nullptr){
        mostrar_aviso("Erro inesperado: esse livro não pertence mais ao acervo.", true);
        return;
    }
    
    try{
        int resultado = Gerenciador_Emprestimo::renovar_emprestimo(*emprestimo, acervo);

        if(resultado > 0){
            Emprestimo* novo = Gerenciador_Emprestimo::buscar_emprestimo(resultado);
            std::string texto = "Empréstimo renovado.";
            if(novo != nullptr){
                texto += " Devolver até " + texto_data(novo->data_Devolucao) + ".";
            }
            mostrar_aviso(texto, false);
        }else if(resultado == 0){
            mostrar_aviso("Há fila para este livro: empréstimo encerrado e você entrou na espera.", false);
        }else{
            mostrar_aviso("Não foi possível renovar o empréstimo.", true);
        }
    }catch(const std::exception& erro){
        mostrar_aviso(erro.what(), true);
    }
}

void TelaMeusEmprestimos::drawTelaMeusEmprestimos(Telas* telaAtual, Usuario* usuario_logado){
    const int LARGURA_CONTEUDO = 920;
    int base_x = ajustarConteudoX(LARGURA_CONTEUDO);
    if(base_x < 300){
        base_x = 300;
    }

    int coluna_id    = base_x;
    int coluna_livro = base_x + 140;
    int coluna_data1 = base_x + 430;
    int coluna_data2 = base_x + 570;
    int coluna_botao1 = base_x + 670;
    int coluna_botao2 = base_x + 790;

    DrawText(
        "MEUS EMPRESTIMOS", ajustarConteudoX(MeasureText("MEUS EMPRESTIMOS", 30)), 100, 30, DARKBLUE);

        //implementar talvez ESTADO ATUAL = regularizado/penalizado com cores diferentes! (verde/vermelho)

    if(usuario_logado == nullptr){
        DrawText("Nenhum usuario logado.", coluna_id, 170, 20, MAROON);
        return;              
    }

    bool penalizado = Validador::checar_usuario_ainda_penalizado(*usuario_logado);

    if(!aviso_texto.empty() && GetTime() - aviso_tempo <= 4.0){
        DrawText(aviso_texto.c_str(), coluna_id, 138, 18, aviso_erro ? RED : DARKGREEN);
    }else if(penalizado){
        DrawText(TextFormat("Você está penalizado até %s.", texto_data(usuario_logado->get_data_penalizacao_fim()).c_str()),
                 coluna_id, 138, 18, RED);
    }

    std::vector<Emprestimo> historico = Gerenciador_Emprestimo::emprestimos_do_usuario(usuario_logado->get_login());
    Data hoje = std::chrono::system_clock::now();
    Acervo_Livro acervo;        
    bool livro_perdido = false;
    int y = 170;

    DrawText("Meus emprestimos ativos", coluna_id, y, 22, DARKBLUE);
        y += 40;

        if(confirmando_renovacao || confirmando_devolucao){
            GuiLock();
        }
        
        int quantidade_ativos = 0;
        for(const Emprestimo& emprestimo : historico){
            if(!emprestimo.ativo){
                continue;
            }

            bool livro_existe = true;
            std::string titulo = get_titulo_do_livro(emprestimo, acervo, livro_existe);
            if(!livro_existe){
                livro_perdido = true;
            }

            bool atrasado = (hoje > emprestimo.data_Devolucao);
            const char* estado = atrasado ? "Venceu no dia" : "Devolver até";

            DrawText(TextFormat("Emprestimo #%d", emprestimo.id_emprestimo), coluna_id, y, 18, DARKBLUE);
            DrawText(titulo.c_str(), coluna_livro, y, 18, livro_existe ? BLACK : MAROON);
            DrawText(TextFormat("%s %s", estado, texto_data(emprestimo.data_Devolucao).c_str()), coluna_data1, y, 18, atrasado ? RED : DARKGRAY);

            bool pode_renovar = (!atrasado && !penalizado && livro_existe && !emprestimo.devolucao_solicitada);
            if(!pode_renovar){
                GuiSetState(STATE_DISABLED);
            }
            if(GuiButton(Rectangle{(float)coluna_botao1, (float)(y-4), 110, 28}, "Renovar")){
                id_renovacao_pendente = emprestimo.id_emprestimo;
                confirmando_renovacao = true;
            }
            GuiSetState(STATE_NORMAL);

            if(emprestimo.devolucao_solicitada){
                DrawText("Em andamento", coluna_botao2, y, 18, MAROON);
            }else if(GuiButton(Rectangle{(float)coluna_botao2, (float)(y-4), 110, 28}, "Devolver")){
                id_devolucao_pendente = emprestimo.id_emprestimo;
                confirmando_devolucao = true;
            }
 
            y += 35;
            quantidade_ativos++;
        }

        if(quantidade_ativos == 0){
            DrawText("Você não tem empréstimos em andamento.", coluna_id, y, 18, GRAY);
            y += 35;
        }
    y += 30;


    DrawText("Minhas reservas", coluna_id, y, 22, DARKBLUE);
    y += 40;

    std::vector<std::string> reservas = Gerenciador_Emprestimo::reservas_do_usuario(usuario_logado->get_login());
    for(const std::string& isbn : reservas){
        const Livro* livro = acervo.BuscarLivro(isbn);
        bool livro_existe = (livro != nullptr);
        if(!livro_existe){
            livro_perdido = true;
        }
        std::string titulo = livro_existe ? livro->get_titulo() : "(Erro: esse livro está fora do acervo)";
        std::string autor  = livro_existe ? livro->get_autor() : "";

        DrawText("Reserva", coluna_id, y, 18, DARKBLUE);
        DrawText(titulo.c_str(), coluna_livro, y, 18, livro_existe ? BLACK : MAROON);
        DrawText(autor.c_str(), coluna_data1, y, 18, DARKGRAY);
        y += 35;
    }
    if(reservas.empty()){
        DrawText("Você não está em nenhuma lista de espera.", coluna_id, y, 18, GRAY);
        y += 35;
    }
    y += 30;

    DrawText("Histórico de emprestimos finalizados", coluna_id, y, 22, DARKBLUE);
    y += 40;

    int quantidade_historico = 0;
    for(const Emprestimo& emprestimo : historico){
        if(emprestimo.ativo){
            continue;
        }
        
        bool livro_existe = true;
        std::string titulo = get_titulo_do_livro(emprestimo, acervo, livro_existe);
        if(!livro_existe){
            livro_perdido = true;
        }
        DrawText(TextFormat("Emprestimo #%d", emprestimo.id_emprestimo), coluna_id, y, 18, DARKBLUE);
        DrawText(titulo.c_str(), coluna_livro, y, 18, BLACK);
        DrawText(TextFormat("Em %s", texto_data(emprestimo.data_Emprestimo).c_str()), coluna_data1, y, 18, DARKGRAY);
        DrawText(TextFormat("Devolvido em %s", texto_data(emprestimo.data_Devolucao_Real).c_str()), coluna_data2, y, 18, DARKGRAY);
        y += 35;
        quantidade_historico++;
    }
    if(quantidade_historico == 0){
        DrawText("Você não possui empréstimos finalizados.", coluna_id, y, 18, GRAY);
    }

    GuiUnlock();

    if(confirmando_renovacao){
        int botao = -1;
        GuiMessageBox(Rectangle{(float)ajustarConteudoX(360), 250, 360, 160},
                      "Renovar emprestimo", "Deseja renovar este emprestimo?", "Sim;Nao", &botao);

        if(botao == 1){
            renovar(id_renovacao_pendente);

            confirmando_renovacao = false;
        }else if(botao == 0 || botao == 2){
            confirmando_renovacao = false;
        }
    }
    if(confirmando_devolucao){
        int botao = -1;
        GuiMessageBox(Rectangle{(float)ajustarConteudoX(360), 250, 360, 160}, "Devolver Emprestimo",
                      "Deseja solicitar a devolução deste empréstimo?", "Sim;Não", &botao);
 
        if(botao == 1){
            if(Gerenciador_Emprestimo::solicitar_devolucao(id_devolucao_pendente)){
                mostrar_aviso("Devolução solicitada com sucesso! Por favor leve seu exemplar ao Bibliotecário", false);
            }else{
                mostrar_aviso("Não foi possível realizar sua devolução.", true);
            }
            confirmando_devolucao = false;
        }else if(botao == 0 || botao == 2){
            confirmando_devolucao = false;
        }
    }
}
