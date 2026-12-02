// Materia: Programación I, Paralelo 4

// Autor:Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 26/10/2026

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

void ContarPalabras();


int main(){

    ContarPalabras();

    return 0;
}


void ContarPalabras(){

    // nombrar el archivo

    ifstream archivo ("texto.txt"); 
    

    string palabra;

    int contador=0;

    while (archivo >> palabra){ //Mientras pueda sacar otra palabra del archivo, sigue contando.

        contador++;
    }

    cout << "La cantidad de palabras que se encuentran en este archivo son: "<< contador << endl;
    archivo.close();



}