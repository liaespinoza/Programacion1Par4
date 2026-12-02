
// Materia: Programación I, Paralelo 4

// Autor:Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 26/10/2026

#include <iostream>
#include <string>
#include <fstream>
#include <cstdio>

using namespace std;

void ActualizarProductos();

int main(){

    ActualizarProductos();

    return 0;
}


void ActualizarProductos(){

    ifstream archivo("productos.txt");
    ofstream archivoNuevo("productos_nuevo.txt");

    string producto;
    string productoBuscar;

    double precio;
    double nuevoPrecio;

    int encontrado=0;

    cout<<"Ingrese el nombre del producto que desea actualizar: "<<endl;
    cin>>productoBuscar;

    cout<<"Ingrese el nuevo precio: "<<endl;
    cin>>nuevoPrecio;

    if(archivo.is_open() && archivoNuevo.is_open()){

        while(archivo>>producto>>precio){

            if(producto==productoBuscar){

                precio=nuevoPrecio;
                encontrado=1;

            }

            archivoNuevo<<producto<<" "<<precio<<endl;

        }

        archivo.close();
        archivoNuevo.close();

        if(encontrado==1){

            remove("productos.txt");
            rename("productos_nuevo.txt","productos.txt");

            cout<<"El precio del producto fue actualizado correctamente."<<endl;

        }
        else{

            remove("productos_nuevo.txt");

            cout<<"El producto no existe en el archivo."<<endl;

        }

    }
    else{

        cout<<"No se pudo abrir el archivo."<<endl;

    }

}
