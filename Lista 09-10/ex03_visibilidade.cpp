#include <iostream>
#include <string>
using namespace std;

class Funcionario {
public:
    string nome;

    Funcionario(const string& n, double s, const string& d) : nome(n), salario(s), documento(d) {}

    string getDocumento() const {
        return documento;
    }

protected:
    double salario;

private:
    string documento;
};

class Gerente : public Funcionario {
private:
    double bonus;

public:
    Gerente(const string& n, double s, const string& d, double b) : Funcionario(n, s, d), bonus(b) {}

    void exibirDados() const {
        cout << "Nome (public): " << nome << endl;
        cout << "Salario (protected): " << salario << endl;
        cout << "Documento (private, via metodo publico da base): " << getDocumento() << endl;
    }

    void aplicarAumento(double percentual) {
        salario += salario * percentual / 100;
    }

    double salarioTotal() const {
        return salario + bonus;
    }
};

class GerenteProtegido : protected Funcionario {
public:
    GerenteProtegido(const string& n, double s, const string& d) : Funcionario(n, s, d) {}

    string mostrarNome() const {
        return nome;
    }
};

int main() {
    Gerente g("Carla Souza", 8000, "123.456.789-00", 1500);

    cout << "--- Acesso dentro da classe derivada ---" << endl;
    g.exibirDados();

    g.aplicarAumento(10);
    cout << "Salario total apos aumento de 10%: " << g.salarioTotal() << endl;

    cout << endl << "--- Acesso no main ---" << endl;
    cout << "g.nome: " << g.nome << endl;
    cout << "g.getDocumento(): " << g.getDocumento() << endl;

    cout << endl << "--- Heranca protected ---" << endl;
    GerenteProtegido gp("Bruno Lima", 7000, "987.654.321-00");
    cout << "Nome obtido por metodo da derivada: " << gp.mostrarNome() << endl;

    return 0;
}
