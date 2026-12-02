// Materia: Programación I, Paralelo 4

// Autor:Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 26/10/2026


#include <iostream>
#include <string>
#include <fstream>

using namespace std;

void CifrarMensaje();

int main(){

    CifrarMensaje();

    return 0;
}


void CifrarMensaje(){

    ifstream archivo("mensaje.txt");
    ofstream archivoNuevo("mensaje_cifrado.txt");

    char caracter;

    if(archivo.is_open() && archivoNuevo.is_open()){

        while(archivo.get(caracter)){

            if(caracter>='a' && caracter<='z'){

                caracter='a'+(caracter-'a'+3)%26;

            }
            else if(caracter>='A' && caracter<='Z'){

                caracter='A'+(caracter-'A'+3)%26;

            }

            archivoNuevo<<caracter;

        }

        cout<<"El mensaje fue cifrado correctamente."<<endl;

    }
    else{

        cout<<"No se pudo abrir el archivo."<<endl;

    }

    archivo.close();
    archivoNuevo.close();

}
