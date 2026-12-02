// Materia: Programación I, Paralelo 4

// Autor: Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 26/10/2026

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

void EncontrarPalabra();

int main() {
    EncontrarPalabra();
    return 0;
}

void EncontrarPalabra() {
    ifstream archivo("datos.txt");

    if (!archivo.is_open()) {
        cout << "Error: No se pudo abrir el archivo datos.txt" << endl;
        return;
    }

    string PalabraBuscada;
    string linea;
    int posicion = 0;
    int contador = 0;

    cout << "Ingrese la frase o la palabra que desea buscar: " << endl;
    getline(cin, PalabraBuscada);

    while (getline(archivo, linea)) {
        posicion = linea.find(PalabraBuscada);

        while (posicion != string::npos) {
            contador++;
            posicion = linea.find(PalabraBuscada, posicion + 1);
        }
    }

    archivo.close();

    cout << "La cantidad que se repite esa frase o palabra es en total de: " << contador << endl;
}
