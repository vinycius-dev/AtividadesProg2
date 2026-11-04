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
        this->preco = 0.01;
        setPreco(preco);
    }

    int getCodigo() {
        return codigo;
    }

    string getDescricao() {
        return descricao;
    }

    double getPreco() {
        return preco;
    }

    void setPreco(double novoPreco) {
        if (novoPreco <= 0) {
            cout << "Preco invalido: " << novoPreco << endl;
            return;
        }
        preco = novoPreco;
    }
};

int main() {
    Produto p(101, "Caneta azul", 2.50);

    cout << "Codigo: " << p.getCodigo() << endl;
    cout << "Descricao: " << p.getDescricao() << endl;
    cout << "Preco: " << p.getPreco() << endl;

    p.setPreco(-5);
    p.setPreco(3.00);

    cout << "Novo preco: " << p.getPreco() << endl;

    return 0;
}
