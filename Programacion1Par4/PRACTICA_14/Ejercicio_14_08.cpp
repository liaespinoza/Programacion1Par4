// Materia: Programación I, Paralelo 4

// Autor: Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 2/12/2026

#include <iostream>
using namespace std;

void conjeturaUllman(int n);

int main() {
    int n;
    cout << "Ingrese un entero n que sea mayor que 1: " << endl;
    cin >> n;

    if (n <= 1) {
        cout << "El numero debe ser mayor que 1." << endl;
    } else {
        cout << "Secuencia de Ullman: ";
        conjeturaUllman(n);
        cout << endl;
    }

    return 0;
}


void conjeturaUllman(int n) {
    cout << n << " ";

    if (n > 1) {
        if (n % 2 == 0) {
            conjeturaUllman(n / 2);
        } else {
            conjeturaUllman((n * 3) + 1);
        }
    }
}
