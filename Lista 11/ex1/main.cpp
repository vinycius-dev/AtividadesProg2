#include <iostream>
#include <string>

namespace Cadastro {
    void exibir() {
        std::cout << "Cadastro: exibindo lista de clientes cadastrados" << std::endl;
    }

    std::string nomeModulo() {
        return "Cadastro";
    }
}

namespace Relatorios {
    void exibir() {
        std::cout << "Relatorios: exibindo relatorio mensal de vendas" << std::endl;
    }

    std::string nomeModulo() {
        return "Relatorios";
    }
}

void usandoDeclaracao() {
    using Cadastro::exibir;
    exibir();
    Relatorios::exibir();
}

void usandoDiretiva() {
    using namespace Relatorios;
    exibir();
    std::cout << "Modulo atual: " << nomeModulo() << std::endl;
}

int main() {
    std::cout << "--- Chamadas com o operador :: ---" << std::endl;
    Cadastro::exibir();
    Relatorios::exibir();

    std::cout << std::endl << "--- Com using (declaracao) ---" << std::endl;
    usandoDeclaracao();

    std::cout << std::endl << "--- Com using namespace (diretiva) ---" << std::endl;
    usandoDiretiva();

    return 0;
}
