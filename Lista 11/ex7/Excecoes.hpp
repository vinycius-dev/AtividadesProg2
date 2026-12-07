#pragma once

#include <exception>
#include <string>

namespace Quiz {

class EntradaInvalidaException : public std::exception {
private:
    std::string mensagem;

public:
    explicit EntradaInvalidaException(const std::string& entrada)
        : mensagem("entrada invalida: \"" + entrada + "\"") {}

    const char* what() const noexcept override {
        return mensagem.c_str();
    }
};

class OpcaoForaDoIntervaloException : public std::exception {
private:
    std::string mensagem;

public:
    OpcaoForaDoIntervaloException(int opcao, int maximo)
        : mensagem("opcao " + std::to_string(opcao) + " nao existe (escolha de 1 a " +
                   std::to_string(maximo) + ")") {}

    const char* what() const noexcept override {
        return mensagem.c_str();
    }
};

}
