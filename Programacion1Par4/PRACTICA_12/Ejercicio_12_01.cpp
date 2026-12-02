// Materia: Programación I, Paralelo 4

// Autor:Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 26/10/2026

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

void GuardarNombres();
void LeerNombres();


int main(){

    GuardarNombres();
    LeerNombres();

    return 0;
}

void GuardarNombres(){

    ofstream archivo ("nombres.txt");

    string nombres;

    int n;

    cout<< "Ingrese la cantidad de nombres desea guardar: " << endl;
    cin>> n;

    for (int i =0; i<n; i++){

        cout<< "Escriba el nombre: "<< endl;
        cin>> nombres;

        archivo<< nombres<< endl;

    }

    archivo.close();

}



void LeerNombres(){

    ifstream archivo ("nombres.txt");

    string nombre;

    while (getline(archivo, nombre)){   // Mientras todavía pueda obtener una línea del archivo, guarda esa línea en nombre y haz lo que está dentro.
        cout << nombre << endl;
    }

    archivo.close();

}