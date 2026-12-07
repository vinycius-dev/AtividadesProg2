#include <iostream>

void executarOutroArquivo();

namespace {
    int contador = 0;

    void registrar(const char* mensagem) {
        contador++;
        std::cout << "[main.cpp #" << contador << "] " << mensagem << std::endl;
    }
}

int main() {
    registrar("programa iniciado");
    registrar("chamando funcao definida em outro arquivo");
    executarOutroArquivo();
    registrar("programa finalizado");
    return 0;
}
