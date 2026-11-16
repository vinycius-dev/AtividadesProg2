#include <iostream>
using namespace std;

class Retangulo {
private:
    double largura;
    double altura;

public:
    Retangulo() : largura(1), altura(1) {}

    Retangulo(double l, double a) : largura(l), altura(a) {}

    Retangulo(double lado) : largura(lado), altura(lado) {}

    double area() const {
        return largura * altura;
    }

    double perimetro() const {
        return 2 * (largura + altura);
    }

    void exibir() const {
        cout << largura << " x " << altura
             << " | Area: " << area()
             << " | Perimetro: " << perimetro() << endl;
    }
};

int main() {
    Retangulo padrao;
    Retangulo retangulo(5, 3);
    Retangulo quadrado(4);

    cout << "Construtor padrao:        ";
    padrao.exibir();

    cout << "Construtor parametrizado: ";
    retangulo.exibir();

    cout << "Construtor de quadrado:   ";
    quadrado.exibir();

    return 0;
}
