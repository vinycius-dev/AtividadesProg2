#include <iostream>
using namespace std;

class Contador {
private:
    unsigned int valor;

public:
    Contador(unsigned int v = 0) : valor(v) {}

    Contador& operator++() {
        ++valor;
        return *this;
    }

    Contador operator++(int) {
        Contador anterior = *this;
        ++valor;
        return anterior;
    }

    unsigned int getValor() const {
        return valor;
    }
};

int main() {
    Contador c(5);

    cout << "Valor inicial: " << c.getValor() << endl << endl;

    cout << "Pre-fixado (++c)" << endl;
    cout << "Antes: " << c.getValor() << endl;
    Contador r1 = ++c;
    cout << "Valor retornado: " << r1.getValor() << endl;
    cout << "Depois: " << c.getValor() << endl << endl;

    cout << "Pos-fixado (c++)" << endl;
    cout << "Antes: " << c.getValor() << endl;
    Contador r2 = c++;
    cout << "Valor retornado: " << r2.getValor() << endl;
    cout << "Depois: " << c.getValor() << endl;

    return 0;
}
