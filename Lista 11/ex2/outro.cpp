#include <iostream>

namespace {
    int contador = 100;

    void registrar(const char* mensagem) {
        contador++;
        std::cout << "[outro.cpp #" << contador << "] " << mensagem << std::endl;
    }
}

void executarOutroArquivo() {
    registrar("funcao auxiliar deste arquivo, sem conflito com a do main.cpp");
}
