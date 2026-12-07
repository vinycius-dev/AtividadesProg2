#pragma once

#include <string>
#include <vector>

namespace Quiz {

class Pergunta {
private:
    std::string enunciado;
    std::vector<std::string> alternativas;
    int correta;

public:
    Pergunta(const std::string& enunciado, const std::vector<std::string>& alternativas, int correta);

    void exibir() const;
    bool verificar(int resposta) const;
    int totalAlternativas() const noexcept;
    std::string respostaCorreta() const;
};

}
