#include <iostream>
#include <string>
using namespace std;

class Aluno {
private:
    string nome;
    double nota;

public:
    Aluno(string nome, double nota) {
        this->nome = nome;
        this->nota = 0;
        setNota(nota);
    }

    string getNome() {
        return nome;
    }

    double getNota() {
        return nota;
    }

    void setNome(string novoNome) {
        if (novoNome.empty()) {
            cout << "Nome invalido" << endl;
            return;
        }
        nome = novoNome;
    }

    void setNota(double novaNota) {
        if (novaNota < 0 || novaNota > 10) {
            cout << "Nota invalida: " << novaNota << endl;
            return;
        }
        nota = novaNota;
    }
};

int main() {
    Aluno a("Joao", 8.5);

    a.setNota(-50);
    a.setNota(9.0);

    cout << a.getNome() << ": " << a.getNota() << endl;

    return 0;
}
