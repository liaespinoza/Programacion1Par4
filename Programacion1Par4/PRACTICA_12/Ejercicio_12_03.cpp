// Materia: Programación I, Paralelo 4

// Autor:Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 26/10/2026

#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

struct Estudiantes{
    string nombre;
    int edad;
    double promedio;
};

void GuardarEstudiantes();
void LeerEstudiantes();

int main(){
    GuardarEstudiantes();
    LeerEstudiantes();

    return 0;
}

void GuardarEstudiantes(){
    ofstream archivo("estudiantes.txt");

    int n = 0;

    cout << "Ingrese la cantidad de estudiantes: " << endl;
    cin >> n;

    vector<Estudiantes> estudiantes;
    estudiantes.resize(n);

    for(int i = 0; i < n; i++){

        cout << "Ingrese el nombre completo del estudiante: " << endl;
        cin.ignore();
        getline(cin, estudiantes[i].nombre);

        cout << "Ingrese la edad del estudiante: " << endl;
        cin >> estudiantes[i].edad;

        cout << "Ingrese el promedio del estudiante: " << endl;
        cin >> estudiantes[i].promedio;

        archivo << estudiantes[i].nombre << endl;
        archivo << estudiantes[i].edad << endl;
        archivo << estudiantes[i].promedio << endl;
    }

    archivo.close();
}

void LeerEstudiantes(){

    Estudiantes estudiante;

    ifstream archivo("estudiantes.txt");

    while(getline(archivo, estudiante.nombre)){

        archivo >> estudiante.edad;
        archivo >> estudiante.promedio;
        archivo.ignore();

        cout << endl;
        cout << "El nombre del estudiante es: " << estudiante.nombre << endl;
        cout << "La edad del estudiante es: " << estudiante.edad << endl;
        cout << "El promedio del estudiante es: " << estudiante.promedio << endl;
    }

    archivo.close();
}