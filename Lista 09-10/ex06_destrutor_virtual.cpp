#include <iostream>
#include <string>
using namespace std;

class Recurso {
public:
    Recurso() {
        cout << "Recurso: construtor" << endl;
    }

    virtual ~Recurso() {
        cout << "Recurso: destrutor" << endl;
    }
};

class RecursoArquivo : public Recurso {
private:
    char* buffer;
    string nomeArquivo;

public:
    RecursoArquivo(const string& nome) : nomeArquivo(nome) {
        buffer = new char[1024];
        cout << "RecursoArquivo: buffer de 1024 bytes alocado para " << nomeArquivo << endl;
    }

    ~RecursoArquivo() override {
        delete[] buffer;
        cout << "RecursoArquivo: buffer de " << nomeArquivo << " liberado" << endl;
    }
};

int main() {
    Recurso* r = new RecursoArquivo("dados.txt");

    cout << "Usando o recurso..." << endl;

    delete r;

    return 0;
}
