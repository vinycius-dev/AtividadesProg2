#include <iostream>
using namespace std;

class NumeroRaso {
public:
    int* valor;

    NumeroRaso(int v) {
        valor = new int(v);
    }
};

class NumeroProfundo {
public:
    int* valor;

    NumeroProfundo(int v) {
        valor = new int(v);
    }

    NumeroProfundo(const NumeroProfundo& outro) {
        valor = new int(*outro.valor);
    }

    ~NumeroProfundo() {
        delete valor;
    }
};

int main() {
    cout << "--- Copia rasa ---" << endl;
    NumeroRaso a(10);
    NumeroRaso b = a;

    cout << "Endereco em a: " << a.valor << endl;
    cout << "Endereco em b: " << b.valor << endl;

    *b.valor = 50;
    cout << "Depois de alterar b -> a = " << *a.valor << ", b = " << *b.valor << endl;

    delete a.valor;

    cout << endl << "--- Copia profunda ---" << endl;
    NumeroProfundo c(10);
    NumeroProfundo d = c;

    cout << "Endereco em c: " << c.valor << endl;
    cout << "Endereco em d: " << d.valor << endl;

    *d.valor = 50;
    cout << "Depois de alterar d -> c = " << *c.valor << ", d = " << *d.valor << endl;

    return 0;
}
