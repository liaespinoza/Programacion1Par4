// Materia: Programación I, Paralelo 4

// Autor:Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 2/12/2026

#include <iostream>
using namespace std;

int Q(int n);

int main() {
    int n;
    cout << "Ingrese un numero entero positivo (n): ";
    cin >> n;

    if (n < 1) {
        cout << "Por favor, ingrese un numero mayor o igual a 1." << endl;
    } else {
        cout << "El resultado de Q(" << n << ") es: " << Q(n) << endl;
    }

    return 0;
}

int Q(int n) {
    
    if (n == 1) {
        return 1;
    }
    
    return (n * n) + Q(n - 1);
}