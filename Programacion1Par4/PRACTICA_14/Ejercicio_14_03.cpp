// Materia: Programación I, Paralelo 4

// Autor:Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 2/12/2026

#include <iostream>

using namespace std;

int Secuencia(int p);

int main(){

    int  posicion=0;

    cout<< "Ingrese la posicion del numero de la secuencia de Fibonacci desea conocer: "<< endl;
    cin>>posicion;
    int resultado=Secuencia(posicion);
    cout<< "El numero que busca es el: "<< resultado<<endl;
    return 0;
}

int Secuencia(int p){

    if (p<=1){
        return p;
    }

    return (Secuencia(p-1)+Secuencia(p-2));
}

