#ifndef TELAGERENCIARPEDIDOS_HPP
#define TELAGERENCIARPEDIDOS_HPP
#include "Bibliotecario.hpp"
#include "FuncoesUteis.hpp"
#include "Gerenciador_Pedidos.hpp"
#include <string>

class TelaGerenciarPedidos{
    private:
        static std::string mensagem;
        static std::string mensagem_erro;
        static bool exibir_mensagem_erro;
        static bool exibir_mensagem;
        static double tempo_inicial;
        static int opcao_botao;
        static bool mostrar_caixinha_status;
        static int id_pedido_selecionado;
        static std::string titulo_pedido_selecionado;
        static int opcao_novo_status; 
    public:
        //aq eu n vou precisar dos d pendente nem dos concluidos, pq tem o de pedir livro q gera os pendentes e o de 
        //catalogar la q acaba c os concluidos 
        static void sincronizar_dono(const SolicitacaoCompra& global);
        static void drawTelaGerenciarPedidos(Telas* telaAtual, Bibliotecario* bibliotecario, Acervo_Livro& acerevoLivro, Acervo_Pessoas& acervoPessoas);
        static void tentar_gerar_status(SolicitacaoCompra& pedido);
        static void tentar_atualizar_status(int id_pedido, std::string novo_status, Bibliotecario* bibliotecario_logado, Acervo_Livro& acervoLivro);
        static void desenhar_pedidos(std::string status, Acervo_Livro& acervoLivro, Bibliotecario* bibliotecario_logado);
};

#endif