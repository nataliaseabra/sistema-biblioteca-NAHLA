#ifndef PROFESSOR_H
#define PROFESSOR_H

#include "Funcionario_Premium.hpp"

class Professor : public Funcionario_Premium{
public:
    Professor(int id, std::string siape, std::string senha, std::string nome);

    std::string exibir_dados() override;
};
#endif