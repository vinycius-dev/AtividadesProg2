#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class ArquivoTexto {
private:
    ofstream arquivo;
    string caminho;

public:
    ArquivoTexto(const string& c) : caminho(c) {
        arquivo.open(caminho);
        if (!arquivo.is_open())
            cerr << "Erro: nao foi possivel abrir o arquivo " << caminho << endl;
        else
            cout << "Arquivo " << caminho << " aberto." << endl;
    }

    ~ArquivoTexto() {
        if (arquivo.is_open()) {
            arquivo.close();
            cout << "Arquivo " << caminho << " fechado pelo destrutor." << endl;
        }
    }

    void escrever(const string& texto) {
        if (arquivo.is_open())
            arquivo << texto << endl;
    }
};

int main() {
    cout << "Inicio do main" << endl;

    {
        ArquivoTexto log("saida.txt");
        log.escrever("Primeira linha");
        log.escrever("Segunda linha");
        cout << "Saindo do bloco..." << endl;
    }

    cout << "Depois do bloco" << endl << endl;

    ArquivoTexto invalido("/pasta_inexistente/teste.txt");

    cout << "Fim do main" << endl;
    return 0;
}
