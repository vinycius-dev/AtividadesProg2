#include "Aluno.hpp"
#include "Aluno.hpp"
#include <vector>

int main() {
    std::vector<Aluno> turma = {
        Aluno("Ana", "2024001", 8.5, 7.0),
        Aluno("Bruno", "2024002", 4.0, 5.5),
        Aluno("Carla", "2024003", 9.0, 9.5)
    };

    for (const Aluno& a : turma) {
        a.exibir();
    }

    return 0;
}
