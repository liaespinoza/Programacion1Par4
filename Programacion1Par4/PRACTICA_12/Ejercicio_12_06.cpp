// Materia: Programación I, Paralelo 4

// Autor:Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 26/10/2026


#include <iostream>
#include <string>
#include <fstream>

using namespace std;

void FiltrarTemperaturas();

int main(){

    FiltrarTemperaturas();

    return 0;
}


void FiltrarTemperaturas(){

    ifstream archivo("temperaturas.txt");
    ofstream archivoNuevo("altas_temperaturas.txt");

    string ciudad;
    double temperatura;
    double limite;

    cout<<"Ingrese la temperatura limite: "<<endl;
    cin>>limite;

    if(archivo.is_open() && archivoNuevo.is_open()){

        while(archivo>>ciudad>>temperatura){

            if(temperatura>limite){

                archivoNuevo<<ciudad<<" "<<temperatura<<endl;

            }

        }

        cout<<"Se guardaron las ciudades con temperaturas superiores a "<<limite<<" grados."<<endl;

    }
    else{

        cout<<"No se pudo abrir el archivo."<<endl;

    }

    archivo.close();
    archivoNuevo.close();

}
