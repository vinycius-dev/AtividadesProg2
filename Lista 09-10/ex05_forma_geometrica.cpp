#include <iostream>
#include <vector>
#include <string>
#include <cmath>
using namespace std;

class FormaGeometrica {
public:
    virtual double calcularArea() const = 0;
    virtual double calcularPerimetro() const = 0;
    virtual string nome() const = 0;
    virtual ~FormaGeometrica() {}
};

class Retangulo : public FormaGeometrica {
private:
    double largura;
    double altura;

public:
    Retangulo(double l, double a) : largura(l), altura(a) {}

    double calcularArea() const override {
        return largura * altura;
    }

    double calcularPerimetro() const override {
        return 2 * (largura + altura);
    }

    string nome() const override {
        return "Retangulo " + to_string((int)largura) + "x" + to_string((int)altura);
    }
};

class Circulo : public FormaGeometrica {
private:
    double raio;

public:
    Circulo(double r) : raio(r) {}

    double calcularArea() const override {
        return M_PI * raio * raio;
    }

    double calcularPerimetro() const override {
        return 2 * M_PI * raio;
    }

    string nome() const override {
        return "Circulo de raio " + to_string((int)raio);
    }
};

int main() {
    vector<FormaGeometrica*> formas;
    formas.push_back(new Retangulo(5, 3));
    formas.push_back(new Circulo(3));
    formas.push_back(new Retangulo(4, 4));
    formas.push_back(new Circulo(1));

    cout.precision(2);
    cout << fixed;

    for (FormaGeometrica* f : formas) {
        cout << f->nome() << endl;
        cout << "  Area: " << f->calcularArea() << endl;
        cout << "  Perimetro: " << f->calcularPerimetro() << endl;
    }

    for (FormaGeometrica* f : formas)
        delete f;

    return 0;
}
