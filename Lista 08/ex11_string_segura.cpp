#include <iostream>
#include <cstring>
#include <utility>
using namespace std;

class StringSegura {
private:
    char* dados = nullptr;
    size_t tamanho = 0;

public:
    StringSegura() = default;

    StringSegura(const char* texto) {
        tamanho = strlen(texto);
        dados = new char[tamanho + 1];
        strcpy(dados, texto);
    }

    ~StringSegura() {
        delete[] dados;
    }

    StringSegura(const StringSegura& outra) {
        tamanho = outra.tamanho;
        dados = new char[tamanho + 1];
        strcpy(dados, outra.dados);
    }

    StringSegura& operator=(const StringSegura&) = delete;

    StringSegura(StringSegura&& outra) noexcept : dados(outra.dados), tamanho(outra.tamanho) {
        outra.dados = nullptr;
        outra.tamanho = 0;
    }

    StringSegura& operator=(StringSegura&& outra) noexcept {
        if (this != &outra) {
            delete[] dados;
            dados = outra.dados;
            tamanho = outra.tamanho;
            outra.dados = nullptr;
            outra.tamanho = 0;
        }
        return *this;
    }

    const char* texto() const {
        return dados ? dados : "(vazia)";
    }
};

int main() {
    StringSegura s1("Ola, mundo");
    cout << "s1: " << s1.texto() << endl;

    StringSegura s2(s1);
    cout << "s2 (construida por copia): " << s2.texto() << endl;

    StringSegura s3(std::move(s1));
    cout << "s3 (construida por movimento): " << s3.texto() << endl;
    cout << "s1 depois do movimento: " << s1.texto() << endl;

    StringSegura s4("Temporaria");
    s4 = std::move(s3);
    cout << "s4 (atribuicao por movimento): " << s4.texto() << endl;
    cout << "s3 depois do movimento: " << s3.texto() << endl;

    // s2 = s4;   erro de compilacao: operator= de copia foi deletado

    return 0;
}
