#include <iostream>
#include <string>
using namespace std;

class Registro {
private:
    string nome;

public:
    Registro(const string& n) : nome(n) {
        cout << "Criando " << nome << endl;
    }

    ~Registro() {
        cout << "Destruindo " << nome << endl;
    }
};

Registro global("Objeto global");

void funcao() {
    Registro local("Objeto da funcao");
    cout << "Executando funcao" << endl;
}

int main() {
    cout << "Inicio do main" << endl;

    Registro r1("Objeto 1 (main)");

    {
        Registro r2("Objeto 2 (bloco)");
        cout << "Dentro do bloco" << endl;
    }

    funcao();

    Registro r3("Objeto 3 (main)");

    cout << "Fim do main" << endl;
    return 0;
}
