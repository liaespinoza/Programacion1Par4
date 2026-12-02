// Materia: Programación I, Paralelo 4

// Autor:Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 2/12/2026

#include <iostream>

using namespace std;

int SumarDigitos(int digito);

int main(){

    int n=0;

    cout<< "Ingrese un digito"<< endl;
    cin>> n;

    int resultado=SumarDigitos(n);
    cout <<"Los digitos sumados, dan como resultado: "<< resultado<<endl;
    return 0;
}

int SumarDigitos(int digito){
    int suma=0;
    //base
    if(digito==0){
        return 0;
    }
    suma = digito %10 + SumarDigitos(digito /10); // se pone de nuevo la funcion para que siga procesando al numero completo restante
    return suma;
    }