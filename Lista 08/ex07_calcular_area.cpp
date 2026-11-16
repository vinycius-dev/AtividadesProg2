#include <iostream>
using namespace std;

double calcularArea(double lado) {
    return lado * lado;
}

double calcularArea(double largura, double altura) {
    return largura * altura;
}

enum Forma { TRIANGULO };

double calcularArea(Forma, double base, double altura) {
    return (base * altura) / 2;
}

int main() {
    cout << "Quadrado de lado 4: " << calcularArea(4.0) << endl;
    cout << "Retangulo 5 x 3: " << calcularArea(5.0, 3.0) << endl;
    cout << "Triangulo base 6 e altura 4: " << calcularArea(TRIANGULO, 6.0, 4.0) << endl;

    return 0;
}
