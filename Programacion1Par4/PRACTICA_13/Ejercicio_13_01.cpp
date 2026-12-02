// Materia: Programación I, Paralelo 4

// Autor:Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 28/10/2026

#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

struct structEstudiante
{
    char ci[10];
    char nombres[30];
    char apellidos[30];
};

struct structNotas
{
    char ci[10];
    char materia[30];
    int calificacion;
};


void Menu ();
void IngresarDatos();
void RegistrarNotas();
void MostrarReportes();

int main(){

    Menu();

    return 0;
}


void Menu (){
    int opcion=0;
    do {

        // solo muestra el menu al usuario no es el menu en si
        cout << "===== SISTEMA ACADEMICO ====" << endl;
        cout << "1. Ingresar datos personales del alumno " << endl;
        cout << "2. Ingresar notas de los estudiantes " << endl;
        cout << "3. Reporte de la lista de los estudiantes ingresados y las notas que tiene asignadas " << endl;
        cout << "4. Salir " << endl;

        cin>> opcion;
        cin.ignore(); // cuando se que debo usar el cin.ignore()

        switch(opcion){

            case 1: {
                IngresarDatos();
                break;
            }

            case 2:{
                RegistrarNotas();
                break;
            }

            case 3: {
                MostrarReportes();    
                break;
            }

            case 4:
            cout << "Saliendo del sistema" << endl;
            break;

            default:
            cout<< "Opcion invalida" << endl;
            break;
        }
    }while (opcion!=4);
}

void IngresarDatos(){
    structEstudiante estudiante;
    structEstudiante nuevo;


    cout << "Ingrese el carnet del estudiante: "<< endl;
    cin.getline(nuevo.ci,10);
    cout << "Ingrese el nombre del estudiante: "<< endl;
    cin.getline(nuevo.nombres,30);
    cout << "Ingrese el apellido del estudiante: "<< endl;
    cin.getline(nuevo.apellidos,30);

    bool existe=false;

    ifstream archivo ("Estudiantes.bin", ios::binary); // leer
     while (archivo.read((char*)&estudiante, sizeof(estudiante))){ //Mientras pueda leer un estudiante completo del archivo, entra al while
        if (strcmp(estudiante.ci,nuevo.ci)==0){ //strcmp compara los dos char[], si devuelve 0 son iguales y si no, no son iguales
            existe=true;
        }
    } 

        archivo.close(); //ya termino de usar el archivo para leer, por eso se utiliza este archivo.close


        if(existe== false){ // no se repitio el CI por lo que se puede registrar al estudiante nuevo
            ofstream archivo ("Estudiantes.bin", ios::binary | ios::app); // ios::app significa agregar algo al final de un archivo
            archivo.write((char*)&nuevo, sizeof(nuevo));

            archivo.close(); // porque ya terminamos de escribir el contenido que queriamos agregar

            cout<< "El estudiante fue registrado correctamente" << endl;
        }
        else{

            cout<< "El estudiante ya existe"<< endl;

        }
    }


void RegistrarNotas(){
    
    structNotas notas;
    structNotas notasNuevas;
    structEstudiante estudiante;


    cout << "Ingrese el carnet del estudiante: "<< endl;
    cin.getline(notasNuevas.ci,10);
    cout << "Ingrese la materia a calificar: "<< endl;
    cin.getline(notasNuevas.materia,30);
    cout << "Ingrese la nota correspondiente: "<< endl;
    cin>> notasNuevas.calificacion;
    cin.ignore();

    bool existe =false;

    ifstream archivo("Estudiantes.bin", ios::binary);
    while(archivo.read(((char*)&estudiante), sizeof(estudiante))){
    if (strcmp(estudiante.ci,notasNuevas.ci)==0){
        existe=true;
    }
   }
    archivo.close();

    if(existe==true){
        bool repeticion=false;

         ifstream archivo("Notas.bin", ios::binary);
         while(archivo.read((char*)&notas, sizeof(notas)))
        {
        if(strcmp(notas.ci, notasNuevas.ci) == 0){
            if (strcmp(notas.materia,notasNuevas.materia)==0){
                repeticion=true;
         }
        }
        }
        archivo.close();

        if (repeticion==true){

            cout << "Materia ya calificada, no se puede editar" << endl;
        }
        if (repeticion==false){
            ofstream archivo ("Notas.bin", ios::binary | ios::app);
            archivo.write((char*)&notasNuevas, sizeof(notasNuevas));

            archivo.close();

            cout<< "La nota en esta materia fue registrada correctamente"<< endl;
        }
    }else{

        cout<<"CI no registrado, debe registrar al alumno primero"<< endl;
    }
}


void MostrarReportes(){

    structEstudiante estudiantes;
    structNotas notas;

    ifstream archivo("Estudiantes.bin", ios::binary);
    while (archivo.read((char*)&estudiantes, sizeof(estudiantes))){

        cout<<"================"<< endl;
        cout<< "CI: "<< estudiantes.ci<<endl;
        cout<< "Nombre: "<<estudiantes.nombres<<endl;
        cout<< "Apellidos: "<<estudiantes.apellidos<<endl;
        cout<< endl;
        cout<< "NOTAS: "<< endl;


    ifstream archivoNotas("Notas.bin", ios::binary);

     bool tieneNotas=false;

    while(archivoNotas.read((char*)&notas, sizeof(notas))){
       
        if (strcmp(estudiantes.ci,notas.ci)==0){
            tieneNotas=true;

            cout<< "Materia: "<< notas.materia<< endl;
            cout<< "Calificacion: "<< notas.calificacion<< endl;

        }
    }

    archivoNotas.close();
    if(!tieneNotas) {
            cout<< "No tiene notas registradas"<< endl;
        }
}

 archivo.close();

}