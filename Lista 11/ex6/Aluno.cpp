#include "Aluno.hpp"
#include <iostream>
#include <iomanip>

Aluno::Aluno(const std::string& nome, const std::string& matricula, double nota1, double nota2)
    : nome(nome), matricula(matricula), nota1(nota1), nota2(nota2) {}

std::string Aluno::getNome() const {
    return nome;
}

std::string Aluno::getMatricula() const {
    return matricula;
}

double Aluno::media() const {
    return (nota1 + nota2) / 2.0;
}

bool Aluno::aprovado() const {
    return media() >= 6.0;
}

void Aluno::exibir() const {
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "Nome: " << nome << " | Matricula: " << matricula
              << " | Media: " << media()
              << " | Situacao: " << (aprovado() ? "Aprovado" : "Reprovado") << std::endl;
}
