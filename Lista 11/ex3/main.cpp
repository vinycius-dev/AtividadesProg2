#include <iostream>
#include <iomanip>
#include <string>

class Produto {
private:
    std::string nome;
    double preco;
    int quantidade;

public:
    Produto(const std::string& nome, double preco, int quantidade)
        : nome(nome), preco(preco), quantidade(quantidade) {}

    friend void exibirProduto(const Produto& p);
};

void exibirProduto(const Produto& p) {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Produto: " << p.nome << std::endl;
    std::cout << "Preco: R$ " << p.preco << std::endl;
    std::cout << "Quantidade: " << p.quantidade << std::endl;
    std::cout << "Total em estoque: R$ " << p.preco * p.quantidade << std::endl;
}

int main() {
    Produto p1("Teclado", 149.90, 12);
    Produto p2("Mouse", 59.50, 30);

    exibirProduto(p1);
    std::cout << std::endl;
    exibirProduto(p2);

    return 0;
}
