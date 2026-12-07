#include <iostream>
#include <stdexcept>

double dividir(double a, double b) {
    if (b == 0) {
        throw std::runtime_error("tentativa de divisao por zero");
    }
    return a / b;
}

int main() {
    double a, b;

    std::cout << "Digite o dividendo: ";
    std::cin >> a;
    std::cout << "Digite o divisor: ";
    std::cin >> b;

    try {
        double resultado = dividir(a, b);
        std::cout << a << " / " << b << " = " << resultado << std::endl;
    } catch (const std::runtime_error& e) {
        std::cout << "Erro: " << e.what() << std::endl;
    }

    std::cout << std::endl << "Testes fixos:" << std::endl;
    double testes[][2] = {{10, 2}, {7, 0}, {9, 3}};

    for (auto& t : testes) {
        try {
            double r = dividir(t[0], t[1]);
            std::cout << t[0] << " / " << t[1] << " = " << r << std::endl;
        } catch (const std::runtime_error& e) {
            std::cout << t[0] << " / " << t[1] << " -> Erro: " << e.what() << std::endl;
        }
    }

    std::cout << "Programa encerrado normalmente." << std::endl;
    return 0;
}
