#include <iostream>
#include <string>
using namespace std;

class Veiculo {
public:
    string marca;

    virtual void emitirSom() const {
        cout << "Vrummm... o motor do veiculo esta funcionando." << endl;
    }

    virtual ~Veiculo() {}
};

class Carro : public Veiculo {
public:
    int numeroPortas;

    void emitirSom() const override {
        cout << "Bi-bi! O carro buzinou." << endl;
    }
};

class Motocicleta : public Veiculo {
public:
    int cilindradas;

    void emitirSom() const override {
        cout << "Ram-ram-ram! A moto acelerou." << endl;
    }
};

int main() {
    Veiculo veiculo;
    veiculo.marca = "Generico";

    Carro carro;
    carro.marca = "Fiat";
    carro.numeroPortas = 2;

    Motocicleta moto;
    moto.marca = "Honda";
    moto.cilindradas = 160;

    cout << veiculo.marca << ": ";
    veiculo.emitirSom();

    cout << carro.marca << " (" << carro.numeroPortas << " portas): ";
    carro.emitirSom();

    cout << moto.marca << " (" << moto.cilindradas << " cc): ";
    moto.emitirSom();

    return 0;
}
