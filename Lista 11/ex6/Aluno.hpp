#ifndef ALUNO_HPP
#define ALUNO_HPP

#include <string>

class Aluno {
private:
    std::string nome;
    std::string matricula;
    double nota1;
    double nota2;

public:
    Aluno(const std::string& nome, const std::string& matricula, double nota1, double nota2);

    std::string getNome() const;
    std::string getMatricula() const;
    double media() const;
    bool aprovado() const;
    void exibir() const;
};

#endif
