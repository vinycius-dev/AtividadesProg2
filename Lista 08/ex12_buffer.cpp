#include <iostream>
#include <stdexcept>
#include <utility>
using namespace std;

class Buffer {
private:
    int* dados;
    size_t tamanho;

public:
    explicit Buffer(size_t n, int valorInicial = 0) : dados(new int[n]), tamanho(n) {
        for (size_t i = 0; i < tamanho; i++)
            dados[i] = valorInicial;
        cout << "[construtor] Buffer de " << tamanho << " elementos" << endl;
    }

    ~Buffer() {
        if (dados)
            cout << "[destrutor] liberando " << tamanho << " elementos" << endl;
        delete[] dados;
    }

    Buffer(const Buffer& outro) : dados(new int[outro.tamanho]), tamanho(outro.tamanho) {
        for (size_t i = 0; i < tamanho; i++)
            dados[i] = outro.dados[i];
        cout << "[copia] copia profunda de " << tamanho << " elementos" << endl;
    }

    Buffer& operator=(const Buffer& outro) {
        if (this != &outro) {
            int* novo = new int[outro.tamanho];
            for (size_t i = 0; i < outro.tamanho; i++)
                novo[i] = outro.dados[i];
            delete[] dados;
            dados = novo;
            tamanho = outro.tamanho;
            cout << "[atribuicao copia]" << endl;
        }
        return *this;
    }

    Buffer(Buffer&& outro) noexcept : dados(outro.dados), tamanho(outro.tamanho) {
        outro.dados = nullptr;
        outro.tamanho = 0;
        cout << "[movimento] recurso transferido" << endl;
    }

    Buffer& operator=(Buffer&& outro) noexcept {
        if (this != &outro) {
            delete[] dados;
            dados = outro.dados;
            tamanho = outro.tamanho;
            outro.dados = nullptr;
            outro.tamanho = 0;
            cout << "[atribuicao movimento]" << endl;
        }
        return *this;
    }

    Buffer operator+(const Buffer& outro) const {
        if (tamanho != outro.tamanho)
            throw invalid_argument("Buffers de tamanhos diferentes nao podem ser somados");

        Buffer resultado(tamanho);
        for (size_t i = 0; i < tamanho; i++)
            resultado.dados[i] = dados[i] + outro.dados[i];
        return resultado;
    }

    int& operator[](size_t i) {
        if (i >= tamanho)
            throw out_of_range("Indice fora do buffer");
        return dados[i];
    }

    size_t getTamanho() const {
        return tamanho;
    }

    void exibir() const {
        cout << "[ ";
        for (size_t i = 0; i < tamanho; i++)
            cout << dados[i] << " ";
        cout << "]" << endl;
    }
};

int main() {
    Buffer a(4);
    Buffer b(4);
    for (size_t i = 0; i < 4; i++) {
        a[i] = i + 1;
        b[i] = (i + 1) * 10;
    }

    cout << "a = "; a.exibir();
    cout << "b = "; b.exibir();
    cout << endl;

    Buffer copia(a);
    copia[0] = 999;
    cout << "copia alterada = "; copia.exibir();
    cout << "a continua     = "; a.exibir();
    cout << endl;

    Buffer soma = a + b;
    cout << "a + b = "; soma.exibir();
    cout << endl;

    Buffer movido(std::move(soma));
    cout << "movido = "; movido.exibir();
    cout << "tamanho de soma apos mover: " << soma.getTamanho() << endl;
    cout << endl;

    Buffer c(3, 7);
    try {
        Buffer erro = a + c;
    } catch (const invalid_argument& e) {
        cout << "Erro: " << e.what() << endl;
    }
    cout << endl;

    cout << "Fim do main" << endl;
    return 0;
}
