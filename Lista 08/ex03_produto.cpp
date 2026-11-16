#include <iostream>
#include <string>
using namespace std;

class Produto {
private:
    const int codigo;
    string nome;
    double preco;

public:
    Produto(int c, const string& n, double p) : codigo(c), nome(n), preco(p) {}

    int getCodigo() const { return codigo; }
    string getNome() const { return nome; }
    double getPreco() const { return preco; }

    void setPreco(double p) { preco = p; }

    void exibir() const {
        cout << "Codigo: " << codigo << " | Nome: " << nome << " | Preco: R$ " << preco << endl;
    }
};

int main() {
    Produto p1(101, "Teclado", 150.00);
    Produto p2(102, "Mouse", 80.50);

    p1.exibir();
    p2.exibir();

    p2.setPreco(75.00);
    cout << "Apos alterar o preco do mouse:" << endl;
    p2.exibir();

    return 0;
}
