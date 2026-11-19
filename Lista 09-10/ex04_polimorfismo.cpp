#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Veiculo {
public:
    string marca;

    Veiculo(const string& m) : marca(m) {}

    virtual void emitirSom() const {
        cout << marca << ": Vrummm... ruido generico de motor." << endl;
    }

    virtual ~Veiculo() {}
};

class Carro : public Veiculo {
public:
    Carro(const string& m) : Veiculo(m) {}

    void emitirSom() const override {
        cout << marca << ": Bi-bi! Buzina do carro." << endl;
    }
};

class Motocicleta : public Veiculo {
public:
    Motocicleta(const string& m) : Veiculo(m) {}

    void emitirSom() const override {
        cout << marca << ": Ram-ram-ram! Ronco da moto." << endl;
    }
};

void tocar(const Veiculo& v) {
    v.emitirSom();
}

int main() {
    Carro carro("Toyota");
    Motocicleta moto("Yamaha");
    Veiculo generico("Generico");

    vector<Veiculo*> garagem = {&carro, &moto, &generico};

    cout << "Percorrendo ponteiros do tipo Veiculo*:" << endl;
    for (Veiculo* v : garagem)
        v->emitirSom();

    cout << endl << "Usando referencias do tipo Veiculo&:" << endl;
    tocar(carro);
    tocar(moto);

    return 0;
}
