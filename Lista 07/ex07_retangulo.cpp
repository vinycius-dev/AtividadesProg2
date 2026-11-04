#include <iostream>
using namespace std;

class Retangulo {
private:
    double largura;
    double altura;

public:
    Retangulo(double largura, double altura) {
        this->largura = 1;
        this->altura = 1;
        setLargura(largura);
        setAltura(altura);
    }

    double getLargura() {
        return largura;
    }

    double getAltura() {
        return altura;
    }

    void setLargura(double l) {
        if (l <= 0) {
            cout << "Largura invalida: " << l << endl;
            return;
        }
        largura = l;
    }

    void setAltura(double a) {
        if (a <= 0) {
            cout << "Altura invalida: " << a << endl;
            return;
        }
        altura = a;
    }

    double area() {
        return largura * altura;
    }

    double perimetro() {
        return 2 * (largura + altura);
    }
};

int main() {
    Retangulo r1(4, 3);
    Retangulo r2(6, 2);

    cout << "R1: area = " << r1.area() << ", perimetro = " << r1.perimetro() << endl;
    cout << "R2: area = " << r2.area() << ", perimetro = " << r2.perimetro() << endl;

    if (r1.area() > r2.area()) {
        cout << "R1 tem area maior" << endl;
    } else if (r2.area() > r1.area()) {
        cout << "R2 tem area maior" << endl;
    } else {
        cout << "As areas sao iguais" << endl;
    }

    if (r1.perimetro() > r2.perimetro()) {
        cout << "R1 tem perimetro maior" << endl;
    } else if (r2.perimetro() > r1.perimetro()) {
        cout << "R2 tem perimetro maior" << endl;
    } else {
        cout << "Os perimetros sao iguais" << endl;
    }

    r1.setAltura(-1);

    return 0;
}
