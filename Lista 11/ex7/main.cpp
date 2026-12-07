#include "Jogo.hpp"
#include <iostream>

int main() {
    Quiz::Jogo jogo;

    jogo.adicionarPergunta(Quiz::Pergunta(
        "Qual palavra-chave lanca uma excecao em C++?",
        {"catch", "throw", "try", "noexcept"}, 2));

    jogo.adicionarPergunta(Quiz::Pergunta(
        "O que um namespace anonimo faz?",
        {"Torna a funcao global", "Restringe a visibilidade ao arquivo",
         "Cria uma classe", "Impede excecoes"}, 2));

    jogo.adicionarPergunta(Quiz::Pergunta(
        "Qual diretiva evita inclusao duplicada de cabecalho?",
        {"#include once", "#define", "#pragma once", "#ifdef main"}, 3));

    jogo.adicionarPergunta(Quiz::Pergunta(
        "Uma funcao friend pode acessar...",
        {"Apenas membros publicos", "Membros privados da classe",
         "Somente construtores", "Nada da classe"}, 2));

    jogo.adicionarPergunta(Quiz::Pergunta(
        "Durante o stack unwinding, os objetos locais sao...",
        {"Ignorados", "Copiados", "Destruidos na ordem inversa da criacao",
         "Destruidos na ordem de criacao"}, 3));

    jogo.iniciar();

    return 0;
}
