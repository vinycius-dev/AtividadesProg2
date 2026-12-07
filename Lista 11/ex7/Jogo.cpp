#include "Jogo.hpp"
#include "Excecoes.hpp"
#include <iostream>
#include <stdexcept>

namespace Quiz {

namespace {
    const int MAX_TENTATIVAS = 3;

    int converterParaInteiro(const std::string& texto) {
        size_t pos = 0;
        int valor;
        try {
            valor = std::stoi(texto, &pos);
        } catch (const std::exception&) {
            throw EntradaInvalidaException(texto);
        }
        if (pos != texto.size()) {
            throw EntradaInvalidaException(texto);
        }
        return valor;
    }
}

Jogo::Jogo() : pontos(0) {}

void Jogo::adicionarPergunta(const Pergunta& p) {
    perguntas.push_back(p);
}

int Jogo::lerResposta(int maximo) const {
    std::string entrada;
    std::cout << "Sua resposta: ";
    std::getline(std::cin, entrada);

    int opcao = converterParaInteiro(entrada);
    if (opcao < 1 || opcao > maximo) {
        throw OpcaoForaDoIntervaloException(opcao, maximo);
    }
    return opcao;
}

void Jogo::iniciar() {
    std::cout << "=====================================" << std::endl;
    std::cout << "        I WANT TO PLAY A GAME        " << std::endl;
    std::cout << "=====================================" << std::endl;
    std::cout << "Responda digitando o numero da alternativa." << std::endl << std::endl;

    int numero = 1;
    for (const Pergunta& p : perguntas) {
        std::cout << "Pergunta " << numero++ << " de " << perguntas.size() << std::endl;
        p.exibir();

        int resposta = 0;
        int tentativas = 0;
        while (resposta == 0) {
            try {
                resposta = lerResposta(p.totalAlternativas());
            } catch (const EntradaInvalidaException& e) {
                std::cout << "Erro: " << e.what() << ". Digite apenas numeros." << std::endl;
            } catch (const OpcaoForaDoIntervaloException& e) {
                std::cout << "Erro: " << e.what() << "." << std::endl;
            }

            if (resposta == 0 && ++tentativas >= MAX_TENTATIVAS) {
                std::cout << "Tentativas esgotadas, pergunta perdida." << std::endl;
                break;
            }
        }

        if (resposta != 0 && p.verificar(resposta)) {
            std::cout << "Correto!" << std::endl;
            pontos++;
        } else {
            std::cout << "Errado! Resposta certa: " << p.respostaCorreta() << std::endl;
        }
        std::cout << std::endl;
    }

    std::cout << "Fim de jogo. Pontuacao: " << pontos << "/" << perguntas.size() << std::endl;
}

int Jogo::getPontos() const noexcept {
    return pontos;
}

}
