#include <iostream>
#include <string>
using namespace std;

class Pessoa {
private:
    string nome;
    int idade;

public:
    Pessoa(string nome, int idade) {
        this->nome = nome;
        this->idade = 0;
        setIdade(idade);
    }

    string getNome() {
        return nome;
    }

    int getIdade() {
        return idade;
    }

    void setIdade(int novaIdade) {
        if (novaIdade < 0) {
            cout << "Idade invalida: " << novaIdade << endl;
            return;
        }
        idade = novaIdade;
    }
};

int main() {
    Pessoa pessoas[4] = {
        Pessoa("Ana", 20),
        Pessoa("Bruno", 34),
        Pessoa("Carla", 17),
        Pessoa("Diego", -5)
    };

    pessoas[3].setIdade(42);

    for (int i = 0; i < 4; i++) {
        cout << "Nome: " << pessoas[i].getNome() << " | Idade: " << pessoas[i].getIdade() << endl;
    }

    return 0;
}
