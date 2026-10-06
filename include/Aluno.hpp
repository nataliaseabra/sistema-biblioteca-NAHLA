/**
 * @file Aluno.hpp
 * @brief No arquivo Aluno.hpp idealizamos a Classe Aluno, que herda de Usuario.
 */
#ifndef ALUNO_H
#define ALUNO_H

#include "Usuario.hpp"
/**
 * @class Aluno
 * @brief Classe que representa um aluno.
 */
class Aluno : public Usuario {
    
    /**
     * @brief Construtor de Aluno, utilizando o construtor de Usuario
     * @param id O id referente a aluno
     * @param matricula A forma de login do aluno
     * @param senha A senha do aluno
     * @param nome O nome do aluno
     */
    Aluno(int id, int matricula, std::string senha, std::string nome) : Usuario(id,  matricula, senha, nome) {}

};
#endif