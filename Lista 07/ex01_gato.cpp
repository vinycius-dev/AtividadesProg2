#include <iostream>
#include <string>
using namespace std;

class Gato {
private:
    string nome;
    int idade;
    double peso;

public:
    Gato(string nome, int idade, double peso) {
        this->nome = nome;
        this->idade = idade;
        this->peso = 1.0;
        setPeso(peso);
    }

    string getNome() {
        return nome;
    }

    int getIdade() {
        return idade;
    }

    double getPeso() {
        return peso;
    }

    void setPeso(double novoPeso) {
        if (novoPeso <= 0) {
            cout << "Peso invalido: " << novoPeso << endl;
            return;
        }
        peso = novoPeso;
    }
};

int main() {
    Gato g("Mingau", 3, 4.5);

    cout << "Nome: " << g.getNome() << endl;
    cout << "Idade: " << g.getIdade() << endl;
    cout << "Peso: " << g.getPeso() << endl;

    g.setPeso(-2);
    g.setPeso(0);
    g.setPeso(5.2);

    cout << "Peso atualizado: " << g.getPeso() << endl;

    return 0;
}
