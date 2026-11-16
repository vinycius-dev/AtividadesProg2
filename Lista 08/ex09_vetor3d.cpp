#include <iostream>
using namespace std;

class Vetor3D {
private:
    double x, y, z;

public:
    Vetor3D(double x = 0, double y = 0, double z = 0) : x(x), y(y), z(z) {}

    Vetor3D operator+(const Vetor3D& outro) const {
        return Vetor3D(x + outro.x, y + outro.y, z + outro.z);
    }

    double operator*(const Vetor3D& outro) const {
        return x * outro.x + y * outro.y + z * outro.z;
    }

    void exibir() const {
        cout << "(" << x << ", " << y << ", " << z << ")";
    }
};

int main() {
    Vetor3D a(1, 2, 3);
    Vetor3D b(4, 5, 6);
    Vetor3D c(1, 0, 0);
    Vetor3D d(0, 1, 0);

    Vetor3D soma = a + b;
    double escalar = a * b;

    cout << "a = "; a.exibir(); cout << endl;
    cout << "b = "; b.exibir(); cout << endl;
    cout << "a + b = "; soma.exibir(); cout << endl;
    cout << "a * b = " << escalar << endl << endl;

    cout << "c = "; c.exibir(); cout << endl;
    cout << "d = "; d.exibir(); cout << endl;
    cout << "c * d = " << c * d << " (vetores perpendiculares)" << endl;

    return 0;
}
