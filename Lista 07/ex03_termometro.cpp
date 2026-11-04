#include <iostream>
using namespace std;

class Termometro {
private:
    double temperaturaCelsius;

public:
    Termometro() {
        temperaturaCelsius = 25.0;
    }

    double getTemperaturaCelsius() {
        return temperaturaCelsius;
    }

    void setTemperaturaCelsius(double t) {
        if (t < -273.15) {
            cout << "Temperatura invalida: " << t << endl;
            return;
        }
        temperaturaCelsius = t;
    }

    double getTemperaturaFahrenheit() {
        return temperaturaCelsius * 9.0 / 5.0 + 32;
    }
};

int main() {
    Termometro t;

    cout << "Celsius: " << t.getTemperaturaCelsius() << endl;
    cout << "Fahrenheit: " << t.getTemperaturaFahrenheit() << endl;

    t.setTemperaturaCelsius(-300);
    t.setTemperaturaCelsius(100);

    cout << "Celsius: " << t.getTemperaturaCelsius() << endl;
    cout << "Fahrenheit: " << t.getTemperaturaFahrenheit() << endl;

    return 0;
}
