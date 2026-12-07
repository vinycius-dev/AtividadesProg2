#include <iostream>
#include <exception>
#include <string>
#include <sstream>
#include <iomanip>

class SaldoInsuficienteException : public std::exception {
private:
    std::string mensagem;

public:
    SaldoInsuficienteException(double saldo, double valor) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2)
            << "saldo insuficiente: saldo = R$ " << saldo << ", saque = R$ " << valor;
        mensagem = oss.str();
    }

    const char* what() const noexcept override {
        return mensagem.c_str();
    }
};

class Recurso {
private:
    std::string nome;

public:
    Recurso(const std::string& nome) : nome(nome) {
        std::cout << "  Construtor: " << nome << std::endl;
    }

    ~Recurso() {
        std::cout << "  Destrutor: " << nome << std::endl;
    }
};

double calcularTaxa(double valor) noexcept {
    return valor * 0.01;
}

void sacar(double saldo, double valor) {
    Recurso r3("objeto local de sacar()");
    if (valor > saldo) {
        throw SaldoInsuficienteException(saldo, valor);
    }
    std::cout << "  Saque realizado" << std::endl;
}

void processar(double saldo, double valor) {
    Recurso r2("objeto local de processar()");
    sacar(saldo, valor);
    std::cout << "  Esta linha nao executa se houver excecao" << std::endl;
}

int main() {
    std::cout << "Taxa (funcao noexcept) sobre 500: " << calcularTaxa(500) << std::endl;
    std::cout << std::endl << "Inicio do main" << std::endl;

    try {
        Recurso r1("objeto local do bloco try");
        processar(100.0, 500.0);
    } catch (const SaldoInsuficienteException& e) {
        std::cout << "  Excecao capturada no main: " << e.what() << std::endl;
    }

    std::cout << "Fim do main" << std::endl;
    return 0;
}
