// Materia: Programación I, Paralelo 4

// Autor:Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 26/10/2026


#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

void ContarDatos();

int main(){

    ContarDatos();

    return 0;
}


void ContarDatos(){

    ifstream archivo("documento.txt");

    string linea;
    string palabra;

    int lineas=0;
    int palabras=0;
    int caracteres=0;

    if(archivo.is_open()){

        while(getline(archivo,linea)){

            lineas++;

            caracteres=caracteres+linea.length();

            stringstream registro(linea);

            while(registro>>palabra){

                palabras++;

            }

        }

        cout<<"Cantidad de lineas: "<<lineas<<endl;
        cout<<"Cantidad de palabras: "<<palabras<<endl;
        cout<<"Cantidad de caracteres: "<<caracteres<<endl;

    }
    else{

        cout<<"No se pudo abrir el archivo."<<endl;

    }

    archivo.close();

}
