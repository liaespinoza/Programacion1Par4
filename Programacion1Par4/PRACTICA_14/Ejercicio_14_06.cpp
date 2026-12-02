// Materia: Programación I, Paralelo 4

// Autor:Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 2/12/2026

#include <iostream>
#include <vector>

using namespace std;

bool CompararVectores (vector <int> vect1, vector <int> vect2, int n);

int main(){
    vector <int> vector1;
    vector <int> vector2;
    int n=0;
    int numero1=0;
    int numero2=0;


    cout << "Ingrese la cantidad de numeros que desea agregar a los vectores: "<< endl;
    cin>> n;

    cout<< "Ahora ingrese los numeros del vector 1: "<< endl;
    for (int i=0; i<n;i++){
        cout<< "Ingrese el numero"<< endl;
        cin>> numero1;
        vector1.push_back(numero1);
    }
    cout<< "Ahora ingrese los numeros del vector 2: "<< endl;
    for(int j=0; j<n;j++){
        cout<< "Ingrese el numero: "<< endl;
        cin>> numero2;
        vector2.push_back(numero2);
    }
    
    if (CompararVectores(vector1, vector2,n)==true){
        cout<<"Los vectores son iguales"<< endl;
    }else {
        cout<< "Los vectores no son iguales"<< endl;
    }

    return 0;

}

bool CompararVectores (vector <int> vect1, vector <int> vect2, int n){

    if(n==0){
        return true;
    }

    if (vect1[n-1] != vect2[n-1]){
        return false;
    }

    return CompararVectores(vect1, vect2, n-1);

}
