#include <iostream>
using namespace std;

class Ponto {
private:
    double x;
    double y;

public:
    Ponto() {
        x = 0;
        y = 0;
    }

    Ponto(double x, double y) {
        this->x = x;
        this->y = y;
    }

    double getX() {
        return x;
    }

    double getY() {
        return y;
    }

    void exibir() {
        cout << "(" << x << ", " << y << ")" << endl;
    }
};

int main() {
    Ponto p1;
    Ponto p2(3.5, -2);

    cout << "p1 = ";
    p1.exibir();
    cout << "p2 = ";
    p2.exibir();

    return 0;
}
