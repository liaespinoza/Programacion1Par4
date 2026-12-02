// Materia: Programación I, Paralelo 4

// Autor: Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 28/10/2026

#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>

using namespace std;

struct structEstudiante
{
    char ci[15];
    char nombres[30];
    char apellidos[30];
    char materia[30];
    int paralelo;
};

void Menu();
void AdicionarEstudiante();
void ListadoHabilitados();
void EliminarEstudiante();
void AdicionarNotasHabilitacion();

int main(){
    Menu();
    return 0;
}

void Menu(){
    int opcion = 0;
    do {
        cout << "===== MENU NOTAS UCB =====" << endl;
        cout << "1. Adicionar Estudiante" << endl;
        cout << "2. Listado de Estudiantes Habilitados" << endl;
        cout << "3. Eliminar un Estudiante" << endl;
        cout << "4. Adicionar notas habilitacion" << endl;
        cout << "5. Salir" << endl;

        cin >> opcion;
        cin.ignore();

        switch(opcion){
            case 1: {
                AdicionarEstudiante();
                break;
            }
            case 2: {
                ListadoHabilitados();
                break;
            }
            case 3: {
                EliminarEstudiante();
                break;
            }
            case 4: {
                AdicionarNotasHabilitacion();
                break;
            }
            case 5: {
                cout << "Saliendo del sistema" << endl;
                break;
            }
            default: {
                cout << "Opcion invalida" << endl;
                break;
            }
        }
    } while (opcion != 5);
}

void AdicionarEstudiante(){
    structEstudiante estudiante;
    structEstudiante nuevo;

    cout << "Ingrese el carnet del estudiante: " << endl;
    cin.getline(nuevo.ci, 15);
    cout << "Ingrese los nombres: " << endl;
    cin.getline(nuevo.nombres, 30);
    cout << "Ingrese los apellidos: " << endl;
    cin.getline(nuevo.apellidos, 30);
    cout << "Ingrese la materia: " << endl;
    cin.getline(nuevo.materia, 30);
    cout << "Ingrese el paralelo: " << endl;
    cin >> nuevo.paralelo;
    cin.ignore();

    bool existe = false;
    ifstream archivo("ESTUDIANTES_UCB.BIN", ios::binary);
    while (archivo.read((char*)&estudiante, sizeof(estudiante))){
        if (strcmp(estudiante.ci, nuevo.ci) == 0 && strcmp(estudiante.materia, nuevo.materia) == 0){
            existe = true;
        }
    }
    archivo.close();

    if (existe == false){
        ofstream archivoSalida("ESTUDIANTES_UCB.BIN", ios::binary | ios::app);
        archivoSalida.write((char*)&nuevo, sizeof(nuevo));
        archivoSalida.close();

        cout << "Estudiante registrado correctamente" << endl;
    } else {
        cout << "El estudiante ya existe" << endl;
    }
}

void ListadoHabilitados(){
    structEstudiante estudiante;

    ifstream archivo("ESTUDIANTES_UCB.BIN", ios::binary);

    double sumaPromedios = 0;
    int cantidadEstudiantes = 0;

    cout << "CARNET\tNOMBRES\tAPELLIDOS\tMATERIA\t\tPARALELO\tNOTA HABILITACION\tESTADO" << endl;

    while (archivo.read((char*)&estudiante, sizeof(estudiante))){
        double notaHabilitacion = 0;
        bool tieneNotaMenor60 = false;
        bool tieneNotas = false;

        ifstream archivoNotas("NOTAS_HABILITACION.TXT");
        char ciTxt[15];
        char matTxt[30];
        char parTexto[10];
        char notaTexto[15];
        char porcTexto[15];

        while (archivoNotas.getline(ciTxt, 15, ';')){
            archivoNotas.getline(matTxt, 30, ';');
            archivoNotas.getline(parTexto, 10, ';');
            archivoNotas.getline(notaTexto, 15, ';');
            archivoNotas.getline(porcTexto, 15);

            int parTxt = atoi(parTexto);
            double nota = atof(notaTexto);
            double porcentaje = atof(porcTexto);

            if (strcmp(estudiante.ci, ciTxt) == 0 && strcmp(estudiante.materia, matTxt) == 0 && estudiante.paralelo == parTxt){
                tieneNotas = true;
                notaHabilitacion = notaHabilitacion + (nota * (porcentaje / 100.0));

                if (nota < 60){
                    tieneNotaMenor60 = true;
                }
            }
        }
        archivoNotas.close();

        cout << estudiante.ci << "\t"
             << estudiante.nombres << "\t"
             << estudiante.apellidos << "\t\t"
             << estudiante.materia << "\t"
             << estudiante.paralelo << "\t\t"
             << notaHabilitacion << "\t\t\t";

        if (tieneNotas == false){
            cout << "SIN NOTAS" << endl;
        } else if (tieneNotaMenor60 == false && notaHabilitacion >= 60){
            cout << "HABILITADO" << endl;
        } else {
            cout << "NO HABILITADO, TIENE UNA NOTA MENOR A 60" << endl;
        }

        sumaPromedios = sumaPromedios + notaHabilitacion;
        cantidadEstudiantes++;
    }

    archivo.close();

    if (cantidadEstudiantes > 0){
        double promedioGeneral = sumaPromedios / cantidadEstudiantes;
        cout << "================================================" << endl;
        cout << "Promedio de notas de habilitacion: " << promedioGeneral << endl;
    }
}

void EliminarEstudiante(){
    structEstudiante estudiante;
    char ciEliminar[15];
    bool encontrado = false;

    cout << "Ingrese el carnet del estudiante a eliminar: " << endl;
    cin.getline(ciEliminar, 15);

    ifstream archivo("ESTUDIANTES_UCB.BIN", ios::binary);
    ofstream archivoTemp("TEMP_ESTUDIANTES.BIN", ios::binary);

    while (archivo.read((char*)&estudiante, sizeof(estudiante))){
        if (strcmp(estudiante.ci, ciEliminar) == 0){
            encontrado = true;
        } else {
            archivoTemp.write((char*)&estudiante, sizeof(estudiante));
        }
    }

    archivo.close();
    archivoTemp.close();

    remove("ESTUDIANTES_UCB.BIN");
    rename("TEMP_ESTUDIANTES.BIN", "ESTUDIANTES_UCB.BIN");

    if (encontrado == true){
        cout << "Estudiante eliminado correctamente" << endl;
    } else {
        cout << "Estudiante no encontrado" << endl;
    }
}

void AdicionarNotasHabilitacion(){
    structEstudiante estudiante;
    char ci[15];
    char materia[30];
    int paralelo;
    double nota;
    double porcentaje;

    cout << "Ingrese el carnet del estudiante: " << endl;
    cin.getline(ci, 15);
    cout << "Ingrese la materia: " << endl;
    cin.getline(materia, 30);
    cout << "Ingrese el paralelo: " << endl;
    cin >> paralelo;
    cout << "Ingrese la nota: " << endl;
    cin >> nota;
    cout << "Ingrese el porcentaje: " << endl;
    cin >> porcentaje;
    cin.ignore();

    bool existe = false;
    ifstream archivo("ESTUDIANTES_UCB.BIN", ios::binary);
    while (archivo.read((char*)&estudiante, sizeof(estudiante))){
        if (strcmp(estudiante.ci, ci) == 0 && strcmp(estudiante.materia, materia) == 0 && estudiante.paralelo == paralelo){
            existe = true;
        }
    }
    archivo.close();

    if (existe == true){
        ofstream archivoNotas("NOTAS_HABILITACION.TXT", ios::app);
        archivoNotas << ci << ";" << materia << ";" << paralelo << ";" << nota << ";" << porcentaje << endl;
        archivoNotas.close();

        cout << "Nota registrada correctamente" << endl;
    } else {
        cout << "El estudiante no existe" << endl;
    }
}
