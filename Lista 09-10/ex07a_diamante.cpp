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

class Impressora : public Dispositivo {
public:
    Impressora(int id) : Dispositivo(id) {}

    void imprimir() const {
        cout << "Imprimindo documento..." << endl;
    }
};

class Scanner : public Dispositivo {
public:
    Scanner(int id) : Dispositivo(id) {}

    void digitalizar() const {
        cout << "Digitalizando documento..." << endl;
    }
};

class Multifuncional : public Impressora, public Scanner {
public:
    Multifuncional(int id) : Impressora(id), Scanner(id) {}
};

int main() {
    Multifuncional m(100);

    cout << endl;
    m.imprimir();
    m.digitalizar();

    cout << endl << "Acessando por cada caminho:" << endl;
    m.Impressora::exibirId();
    m.Scanner::exibirId();

    m.Scanner::identificador = 200;
    cout << endl << "Depois de alterar o id pelo caminho do Scanner:" << endl;
    m.Impressora::exibirId();
    m.Scanner::exibirId();

    Dispositivo* viaImpressora = static_cast<Impressora*>(&m);
    Dispositivo* viaScanner = static_cast<Scanner*>(&m);
    cout << endl << "Endereco do Dispositivo via Impressora: " << viaImpressora << endl;
    cout << "Endereco do Dispositivo via Scanner:    " << viaScanner << endl;
    cout << "sizeof(Multifuncional): " << sizeof(Multifuncional) << " bytes" << endl;

    return 0;
}
