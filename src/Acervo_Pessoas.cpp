#include "Acervo_Pessoas.hpp"
#include <iostream>

/**
 * @class Acervo_Pessoas.cpp
 * @brief Faz a verificação de cada elemento
 */
void Pessoa::exibirInformacoes() const { ///Busca
    std::cout << "ID: " << id << " | Nome: " << nome << " | Senha: " << senha << std::endl;
}

/**
 * @class Acervo_Pessoas.cpp
 * @brief Gerenciar o cadastro e a consulta de pessoas na lista do acervo
 */
void AcervoPessoas::inserirPessoa(int id, const std::string& nome, const std::string& senha) { /// identificaçao de cada elemento
    pessoas.push_back({id, nome, senha}); /// Adiciona uma nova pessoa 
}

const Pessoa* AcervoPessoas::buscarPessoaPorId(int id) const { /// Buscar pessoa cadastrada
    for (const auto& pessoa : pessoas) { ///Examinar ou buscar dados sem alterar nenhuma informação
        if (pessoa.id == id) { /// Compara a pessoa atual com o que estou procurando
            return &pessoa; // Retorna o endereço da pessoa encontrada
        }
    }
    return nullptr; // Retorna nulo caso não encontre
}
/**
 * @class AcervoPessoas
 * @brief Procurar e remover uma pessoa do acervo pelo id
 */

bool AcervoPessoas::removerPessoaPorId(int id) { /// 
    for (auto it = pessoas.begin(); it != pessoas.end(); ++it) { 
        if (it->id == id) { ///Faz a verificação do id fornecido
            pessoas.erase(it); // Remove o elemento específico
            return true;        /// Indica que a pessoa foi encontrada e removida com sucesso
        }
    }
    return false; /// Retorna falso se o id não for encontrado
}

/**
 * @class AcervoPessoas
 * @brief  Validar se há pessoa cadastrada 
 */
void AcervoPessoas::listarPessoas() const {
    std::cout << "\n--- Registro de Pessoas ---" << std::endl;
 
    if (pessoas.empty()) { /// Faz a verificação dos dados
        std::cout << "Nenhuma pessoa cadastrada." << std::endl; ///Não tendo nada, ela retorna. 
        return;
    }

    for (const auto& pessoa : pessoas) { /// Itera sobre a lista e exibe as informações de cada uma
        pessoa.exibirInformacoes(); ///Exibir os dados cadastrados
    }
}