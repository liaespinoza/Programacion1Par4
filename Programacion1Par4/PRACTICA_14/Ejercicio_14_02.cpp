// Materia: Programación I, Paralelo 4

// Autor:Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 2/12/2026
#include <iostream>

using namespace std;

int Potencia(int b, int e);

int main (){
    int base=0;
    int exponente=0;
    cout<< "Ingrese el valor de su base: "<< endl;
    cin>>base;
    cout<< "Ingrese el valor de su exponente"<< endl;
    cin>>exponente;

    int resultado=Potencia(base, exponente);
    cout<<"El exponente es: "<< resultado<<endl;
    return 0;
}


int Potencia(int b, int e){
    //caso base
    if(e==0){
        return 1; // es 1 porque cualquier numero elevado a la 0 da como resultado 1
    }

    return b* Potencia(b,e-1); // Primero sacamos la base afuera a multiplicar y luego se aplica la misma funcion a nuemro restante y se repite en cadena
    // donde se vuelve a sacar la base y se multiplica por lo restante hasta que e es igual a 0 y asi solo seria una multiplicaion normal de la cantidad pedida de e
}