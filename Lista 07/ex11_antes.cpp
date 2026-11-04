#include <iostream>
#include <string>
using namespace std;

class Aluno {
public:
    string nome;
    double nota;
};

int main() {
    Aluno a;
    a.nome = "Joao";
    a.nota = -50;

    cout << a.nome << ": " << a.nota << endl;

    return 0;
}
