#pragma once

#include "Pergunta.hpp"
#include <vector>
#include <string>

namespace Quiz {

class Jogo {
private:
    std::vector<Pergunta> perguntas;
    int pontos;

    int lerResposta(int maximo) const;

public:
    Jogo();

    void adicionarPergunta(const Pergunta& p);
    void iniciar();
    int getPontos() const noexcept;
};

}
