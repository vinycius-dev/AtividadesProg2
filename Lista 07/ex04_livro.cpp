#include <iostream>
#include <string>
using namespace std;

class Livro {
private:
    string titulo;
    string autor;
    int paginas;

public:
    Livro(string titulo, string autor, int paginas) {
        this->titulo = titulo;
        this->autor = autor;
        this->paginas = 1;
        setPaginas(paginas);
    }

    string getTitulo() {
        return titulo;
    }

    string getAutor() {
        return autor;
    }

    int getPaginas() {
        return paginas;
    }

    void setTitulo(string titulo) {
        this->titulo = titulo;
    }

    void setAutor(string autor) {
        this->autor = autor;
    }

    void setPaginas(int paginas) {
        if (paginas <= 0) {
            cout << "Numero de paginas invalido: " << paginas << endl;
            return;
        }
        this->paginas = paginas;
    }

    void exibir() {
        cout << "Titulo: " << titulo << " | Autor: " << autor << " | Paginas: " << paginas << endl;
    }
};

int main() {
    Livro l1("Dom Casmurro", "Machado de Assis", 256);
    Livro l2("O Cortico", "Aluisio Azevedo", 304);
    Livro l3("Vidas Secas", "Graciliano Ramos", 176);

    l1.exibir();
    l2.exibir();
    l3.exibir();

    return 0;
}
