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
int TelaMeusEmprestimos::aba_atual = 0;

const int TelaMeusEmprestimos::coluna_titulo   = 300;
const int TelaMeusEmprestimos::coluna_data     = 600;
const int TelaMeusEmprestimos::coluna_renovar  = 760;
const int TelaMeusEmprestimos::coluna_devolver = 880;
const int TelaMeusEmprestimos::linha_lista     = 215;
const int TelaMeusEmprestimos::linha_distancia = 35;

std::string TelaMeusEmprestimos::texto_data(Data data){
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

std::string TelaMeusEmprestimos::get_titulo_do_livro(const std::string& ISBN, const Acervo_Livro& acervo, bool& encontrado){
    const Livro* livro = acervo.BuscarLivro(ISBN);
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
            std::string texto = "Empréstimo renovado com sucesso!";
            if(novo != nullptr){
                texto += " Devolver até " + texto_data(novo->data_Devolucao) + ".";
            }
            mostrar_aviso(texto, false);
        }else if(resultado == 0){
            mostrar_aviso("Há fila para este livro: o empréstimo foi encerrado e você entrou na espera.", false);
        }else{
            mostrar_aviso("Não foi possível renovar o empréstimo.", true);
        }
    }catch(const std::exception& erro){
        mostrar_aviso(erro.what(), true);
    }
}

void TelaMeusEmprestimos::drawTelaEmprestimosAtivos(const std::vector<Emprestimo>& emprestimos){
    Acervo_Livro acervo;
    Data hoje = std::chrono::system_clock::now();
    int y = linha_lista;

    int quantidade_ativos = 0;
    for(const Emprestimo& emprestimo : emprestimos){
        if(!emprestimo.ativo || emprestimo.devolucao_solicitada){
            continue;
        }

        bool livro_existe = true;
        std::string titulo = get_titulo_do_livro(emprestimo.isbn, acervo, livro_existe);
    
        bool atrasado = (hoje > emprestimo.data_Devolucao);
        DrawText((titulo).c_str(), coluna_titulo, y, 18, livro_existe ? BLACK : MAROON);
        DrawText(texto_data(emprestimo.data_Devolucao).c_str(), coluna_data, y, 18, atrasado ? RED : DARKGRAY);

        if(GuiButton(Rectangle{(float)coluna_renovar, (float)y, 110, 28}, "Renovar")){
            id_renovacao_pendente = emprestimo.id_emprestimo;
            confirmando_renovacao = true;
        }
 
        if(GuiButton(Rectangle{(float)coluna_devolver, (float)y, 110, 28}, "Devolver")){
            id_devolucao_pendente = emprestimo.id_emprestimo;
            confirmando_devolucao = true;
        }

        quantidade_ativos++;
        y += linha_distancia;
    }
        if(quantidade_ativos == 0){
            DrawText("Você ainda não possui empréstimos em andamento.", coluna_titulo, y, 18, GRAY);
        }
}

void TelaMeusEmprestimos::drawTelaDevolucoes(const std::vector<Emprestimo>& emprestimos){
    Acervo_Livro acervo;
    int y = linha_lista;

    int quantidade_solicitada = 0;
    for (const Emprestimo& emprestimo : emprestimos){
        if(!emprestimo.ativo || !emprestimo.devolucao_solicitada){
            continue;
        }

        bool livro_existe = true;
        std::string titulo = get_titulo_do_livro(emprestimo.isbn, acervo, livro_existe);
    
        DrawText(titulo.c_str(), coluna_titulo, y, 18, livro_existe ? BLACK : MAROON);
        DrawText(("Pedido em " + texto_data(emprestimo.data_Devolucao_Real)).c_str(), coluna_data, y, 18, GRAY);
        DrawText("Aguardando confirmação do bibliotecário", coluna_renovar, y, 18, ORANGE);

        y += 35;
        quantidade_solicitada++;
    }
    if(quantidade_solicitada == 0){
        DrawText("Você não tem devoluções em andamento", coluna_titulo, y, 18, GRAY);
    }
}

void TelaMeusEmprestimos::drawTelaReservas(const std::vector<std::string>& reservas){
    Acervo_Livro acervo;
    int y = linha_lista;

    int listas_espera = 0;
    for(const std::string& isbn : reservas){
        bool livro_existe = true;
        std::string titulo = get_titulo_do_livro(isbn, acervo, livro_existe);
    
        DrawText(titulo.c_str(), coluna_titulo, y, 18, livro_existe ? BLACK : MAROON);
        
        y += 35;
        listas_espera++;
    }
    if(listas_espera == 0){
        DrawText("Você ainda não está em nenhuma lista de espera", coluna_titulo, y, 18, GRAY);
    }
}
void TelaMeusEmprestimos::drawTelaHistoricoEmprestimos(const std::vector<Emprestimo>& emprestimos){
    Acervo_Livro acervo;
    int y = linha_lista;

    int quantidade_historico = 0;
    for(const Emprestimo& emprestimo : emprestimos){
        if(emprestimo.ativo){
            continue;
        }
        bool livro_existe = true;
        std::string titulo = get_titulo_do_livro(emprestimo.isbn, acervo, livro_existe);
    
        DrawText(titulo.c_str(), coluna_titulo, y, 18, livro_existe ? BLACK : MAROON);
        DrawText(("Devolvido em " + texto_data(emprestimo.data_Devolucao_Real)).c_str(), coluna_data, y, 18, GRAY);

        y += linha_distancia;
        quantidade_historico++;
    }
    if(quantidade_historico == 0){
        DrawText("Você ainda não possui empréstimos finalizados.", coluna_titulo, y, 18, GRAY);
    }
}

void TelaMeusEmprestimos::drawTelaConfirmacao(){
    if(confirmando_renovacao){
        int botao = -1;
        GuiMessageBox(Rectangle{(float)ajustarConteudoX(360), 250, 360, 160}, "Renovar Empréstimo", "Deseja renovar este empréstimo?", "Sim;Não", &botao);
        if(botao == 1){
            renovar(id_renovacao_pendente);
            confirmando_renovacao = false;
        }else if(botao == 0 || botao == 2){
            confirmando_renovacao = false;
        }
    }
    if(confirmando_devolucao){
        int botao = -1;
        GuiMessageBox(Rectangle{(float)ajustarConteudoX(360), 250, 360, 160}, "Devolver Empréstimo", "Deseja devolver este empréstimo?", "Sim;Não", &botao);
        if(botao == 1){
            if(Gerenciador_Emprestimo::solicitar_devolucao(id_devolucao_pendente)){
                mostrar_aviso("Devolução solicitada com sucesso! Por favor leve seu exemplar ao Bibliotecário", false);
            }else{
                mostrar_aviso("Não foi possível realizar sua devolução. Por favor cheque os critérios", true);
            }
            confirmando_devolucao = false;
        }else if(botao == 0 || botao == 2){
            confirmando_devolucao = false;
        }
    }
}
void TelaMeusEmprestimos::drawTelaMeusEmprestimos(Telas* telaAtual, Usuario* usuario_logado){
    DrawText("Meus Empréstimos", ajustarConteudoX(MeasureText("Meus Empréstimos", 30)), 85, 30, DARKBLUE);

    if(usuario_logado == nullptr){
        DrawText("Nenhum usuario logado.", coluna_titulo, 180, 20, MAROON);
        return;              
    }

    bool penalizado = Validador::checar_usuario_ainda_penalizado(*usuario_logado);

    if(!aviso_texto.empty() && GetTime() - aviso_tempo <= 4.0){
        DrawText(aviso_texto.c_str(), coluna_titulo, 180, 18, aviso_erro ? RED : DARKGREEN);
    }else if(penalizado){
        DrawText(TextFormat("Você está penalizado até %s.", texto_data(usuario_logado->get_data_penalizacao_fim()).c_str()),
                 coluna_titulo, 180, 18, RED);
    }

    std::vector<Emprestimo> emprestimos = Gerenciador_Emprestimo::emprestimos_totais_usuario(usuario_logado->get_login());
    std::vector<std::string> reservas = Gerenciador_Emprestimo::reservas_do_usuario(usuario_logado->get_login());

    if(confirmando_renovacao || confirmando_devolucao){
        GuiLock();
    }

    GuiToggleGroup(Rectangle{(float)coluna_titulo, 125, 200, 53}, "EMPRESTIMOS ATIVOS;DEVOLUÇÕES;RESERVAS;HISTÓRICO DE EMPRÉSTIMOS", &aba_atual);

    switch(aba_atual){
        case 0:
            drawTelaEmprestimosAtivos(emprestimos);
            break;
        case 1: 
            drawTelaDevolucoes(emprestimos);
            break;
        case 2:
            drawTelaReservas(reservas);
            break;
        case 3:
            drawTelaHistoricoEmprestimos(emprestimos);
            break;
        default:
            break;
    }
    GuiUnlock();
    drawTelaConfirmacao();
}
