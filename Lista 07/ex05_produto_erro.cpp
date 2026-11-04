#include <iostream>
#include <string>
using namespace std;

class Produto {
private:
    int codigo;
    string descricao;
    double preco;

public:
    Produto(int codigo, string descricao, double preco) {
        this->codigo = codigo;
        this->descricao = descricao;
        this->preco = preco;
    }
};

int main() {
    Produto p(101, "Caneta azul", 2.50);

    p.preco = -10;
    cout << p.codigo << endl;

    return 0;
}
