#include <iostream>
using namespace std;

class Dispositivo {
public:
    int identificador;

    Dispositivo(int id = 0) : identificador(id) {
        cout << "Construindo Dispositivo (id " << identificador << ")" << endl;
    }

    void exibirId() const {
        cout << "Identificador: " << identificador << endl;
    }
};

class Impressora : virtual public Dispositivo {
public:
    Impressora(int id) : Dispositivo(id) {}

    void imprimir() const {
        cout << "Imprimindo documento..." << endl;
    }
};

class Scanner : virtual public Dispositivo {
public:
    Scanner(int id) : Dispositivo(id) {}

    void digitalizar() const {
        cout << "Digitalizando documento..." << endl;
    }
};

class Multifuncional : public Impressora, public Scanner {
public:
    Multifuncional(int id) : Dispositivo(id), Impressora(id), Scanner(id) {}
};

int main() {
    Multifuncional m(100);

    cout << endl;
    m.imprimir();
    m.digitalizar();

    cout << endl << "Acesso direto, sem ambiguidade:" << endl;
    m.exibirId();

    m.identificador = 200;
    cout << endl << "Depois de alterar o id:" << endl;
    m.Impressora::exibirId();
    m.Scanner::exibirId();

    Dispositivo* viaImpressora = static_cast<Impressora*>(&m);
    Dispositivo* viaScanner = static_cast<Scanner*>(&m);
    cout << endl << "Endereco do Dispositivo via Impressora: " << viaImpressora << endl;
    cout << "Endereco do Dispositivo via Scanner:    " << viaScanner << endl;

    return 0;
}
