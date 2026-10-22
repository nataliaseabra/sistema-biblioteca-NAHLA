#ifndef PROFESSOR_H
#define PROFESSOR_H

#include "Funcionario.hpp"

class Professor : public Funcionario{
    public:
    
    Professor(int id, std::string siape, std::string nome, std::string senha);  
    // Declaração dos métodos virtuais herdados que estavam em falta:
        int get_limite_dias() override;
        int get_limite_obras() override;  
};
#endif