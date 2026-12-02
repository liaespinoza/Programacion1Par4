// Materia: Programación I, Paralelo 4

// Autor:Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 26/10/2026


#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

void CalcularPromedios();

int main(){

    CalcularPromedios();

    return 0;
}


void CalcularPromedios(){

    ifstream archivo("calificaciones.txt");
    ofstream archivoNuevo("promedios.txt");

    string linea;
    string nombre;

    double nota;
    double suma;
    double promedio;

    int contador;

    if(archivo.is_open() && archivoNuevo.is_open()){

        while(getline(archivo,linea)){

            stringstream registro(linea);

            registro>>nombre;

            suma=0;
            contador=0;

            while(registro>>nota){

                suma=suma+nota;
                contador++;

            }

            if(contador>0){

                promedio=suma/contador;

                archivoNuevo<<nombre<<" "<<promedio<<endl;

            }

        }

        cout<<"Los promedios fueron guardados correctamente."<<endl;

    }
    else{

        cout<<"No se pudo abrir el archivo."<<endl;

    }

    archivo.close();
    archivoNuevo.close();

}
