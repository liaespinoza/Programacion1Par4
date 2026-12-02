// Materia: Programación I, Paralelo 4

// Autor:Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 2/12/2026

#include <iostream>

using namespace std;

int AlgoritmoEuclides (int dividendo1, int divisor1 );

int main (){
    int divisor=0;
    int dividendo=0;
    cout<< "Escriba el dividendo: "<<endl;
    cin>>dividendo;
    cout<< "Escriba el divisor"<< endl;
    cin>> divisor;
    int resultado=AlgoritmoEuclides(dividendo, divisor);
    cout<< "El maximo comun divisor es: "<< resultado<< endl;
    return 0;
}

int AlgoritmoEuclides (int dividendo1, int divisor1){
    if (divisor1==0){ // no se necesito que el residuo entre el dividendo y divisor sea 0, solo se necesita comprobar que el divisor sea igual a 0 para saber que el dividendo es el MCD
        return dividendo1;
    }

    return AlgoritmoEuclides(divisor1, dividendo1%divisor1); // no hay necesidad de nombras variables dentro del algoritmo hay que ponerlas de esta forma
}
