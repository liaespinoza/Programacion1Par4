// Materia: Programación I, Paralelo 4

// Autor:Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 2/12/2026

#include <iostream>
#include <vector>

using namespace std;

int SumaVector (vector <int> num, int numIngresados);

int main (){

    vector <int> numeros;
    int n=0;
    int numerosRegistro=0;

    cout<<"Cuantos numeros desea ingresar al vector: "<< endl;
    cin>>n;

    for (int i = 0; i < n; i++)
    {
        cout<<"Escribe el numero: "<< endl;
        cin>>numerosRegistro;
        numeros.push_back(numerosRegistro); // guardando en el vector los numeros que da el usuario
    }

    int resultado=SumaVector(numeros,n);
    cout<<"La suma de los numeros dentro del vector, da como resultado: " <<resultado<< endl;
    
    return 0;
}

int SumaVector (vector <int> num, int numIngresados ){

    if(numIngresados==0){
        return 0;
    }

    return num[numIngresados-1]+SumaVector(num, numIngresados-1); // se vuelve a poner en funcion el vector pero se le resta 1 al numero de ingreso significando que ya se esta sumando en el conjunto
}




