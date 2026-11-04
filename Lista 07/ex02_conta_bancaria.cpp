#include <iostream>
#include <string>
using namespace std;

class ContaBancaria {
private:
    string numeroConta;
    double saldo;

public:
    ContaBancaria(string numeroConta) {
        this->numeroConta = numeroConta;
        saldo = 0;
    }

    string getNumeroConta() {
        return numeroConta;
    }

    double getSaldo() {
        return saldo;
    }

    void depositar(double valor) {
        if (valor <= 0) {
            cout << "Deposito invalido: " << valor << endl;
            return;
        }
        saldo += valor;
    }

    void sacar(double valor) {
        if (valor <= 0) {
            cout << "Saque invalido: " << valor << endl;
            return;
        }
        if (valor > saldo) {
            cout << "Saldo insuficiente para sacar " << valor << endl;
            return;
        }
        saldo -= valor;
    }
};

int main() {
    ContaBancaria c("12345-6");

    cout << "Conta: " << c.getNumeroConta() << endl;
    cout << "Saldo inicial: " << c.getSaldo() << endl;

    c.depositar(500);
    c.depositar(-50);
    c.sacar(200);
    c.sacar(1000);

    cout << "Saldo final: " << c.getSaldo() << endl;

    return 0;
}
