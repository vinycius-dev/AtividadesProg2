#include <iostream>
using namespace std;

class MatrizDinamica {
private:
    int linhas;
    int colunas;
    int** dados;

public:
    MatrizDinamica(int l, int c) : linhas(l), colunas(c) {
        dados = new int*[linhas];
        for (int i = 0; i < linhas; i++) {
            dados[i] = new int[colunas];
            for (int j = 0; j < colunas; j++)
                dados[i][j] = 0;
        }
    }

    MatrizDinamica(const MatrizDinamica& outra) : linhas(outra.linhas), colunas(outra.colunas) {
        dados = new int*[linhas];
        for (int i = 0; i < linhas; i++) {
            dados[i] = new int[colunas];
            for (int j = 0; j < colunas; j++)
                dados[i][j] = outra.dados[i][j];
        }
    }

    ~MatrizDinamica() {
        for (int i = 0; i < linhas; i++)
            delete[] dados[i];
        delete[] dados;
    }

    void definir(int i, int j, int valor) {
        dados[i][j] = valor;
    }

    int obter(int i, int j) const {
        return dados[i][j];
    }

    void exibir() const {
        for (int i = 0; i < linhas; i++) {
            for (int j = 0; j < colunas; j++)
                cout << dados[i][j] << "\t";
            cout << endl;
        }
    }
};

int main() {
    MatrizDinamica original(3, 3);

    int valor = 1;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            original.definir(i, j, valor++);

    MatrizDinamica copia(original);

    copia.definir(0, 0, 100);
    copia.definir(1, 1, 200);
    copia.definir(2, 2, 300);

    cout << "Matriz original:" << endl;
    original.exibir();

    cout << endl << "Matriz copia (alterada):" << endl;
    copia.exibir();

    if (original.obter(0, 0) == 1 && original.obter(1, 1) == 5 && original.obter(2, 2) == 9)
        cout << endl << "A original permaneceu inalterada." << endl;

    return 0;
}
