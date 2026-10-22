#ifndef PROFESSOR_H
#define PROFESSOR_H

#include "Funcionario_Premium.hpp"

class Professor : public Funcionario_Premium{
public:
    Professor(int id, std::string siape, std::string senha, std::string nome);
    
    int get_limite_dias() override;

    int get_limite_obras() override;
};
#endif