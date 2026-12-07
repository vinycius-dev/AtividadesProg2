#include "Pergunta.hpp"
#include <iostream>

namespace Quiz {

Pergunta::Pergunta(const std::string& enunciado, const std::vector<std::string>& alternativas, int correta)
    : enunciado(enunciado), alternativas(alternativas), correta(correta) {}

void Pergunta::exibir() const {
    std::cout << enunciado << std::endl;
    for (size_t i = 0; i < alternativas.size(); i++) {
        std::cout << "  " << i + 1 << ") " << alternativas[i] << std::endl;
    }
}

bool Pergunta::verificar(int resposta) const {
    return resposta == correta;
}

int Pergunta::totalAlternativas() const noexcept {
    return static_cast<int>(alternativas.size());
}

std::string Pergunta::respostaCorreta() const {
    return alternativas[correta - 1];
}

}
