#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Dinheiro {
private:
    double valor;

public:
    Dinheiro(double v) : valor(v) {}

    Dinheiro operator+(const Dinheiro& outro) const {
        return Dinheiro(valor + outro.valor);
    }

    double getValor() const { return valor; }
};

class Cadastro {
public:
    vector<string> registros;

    Cadastro operator+(const string& nome) const {
        Cadastro novo = *this;
        for (size_t i = 0; i < novo.registros.size(); i++) {
            if (novo.registros[i] == nome) {
                novo.registros.erase(novo.registros.begin() + i);
                break;
            }
        }
        return novo;
    }

    void remover(const string& nome) {
        for (size_t i = 0; i < registros.size(); i++) {
            if (registros[i] == nome) {
                registros.erase(registros.begin() + i);
                break;
            }
        }
    }
};

// Dinheiro operator**(const Dinheiro& a, const Dinheiro& b);  (a) nao compila: ** nao existe em C++
// int operator+(int a, int b);                                (d) nao compila: precisa de ao menos um tipo definido pelo usuario

int main() {
    Dinheiro a(10.5), b(4.5);
    Dinheiro c = a + b;
    cout << "(c) Soma entre objetos: " << c.getValor() << endl;

    int r = 2 + 3 * 4;
    cout << "(b) 2 + 3 * 4 = " << r << " (a precedencia de * continua maior)" << endl;

    Cadastro cad;
    cad.registros = {"Ana", "Bruno", "Carla"};

    Cadastro resultado = cad + "Bruno";
    cout << "(e) Apos cad + \"Bruno\", total de registros: " << resultado.registros.size() << endl;

    cad.remover("Bruno");
    cout << "    Usando remover(\"Bruno\"), total de registros: " << cad.registros.size() << endl;

    return 0;
}
