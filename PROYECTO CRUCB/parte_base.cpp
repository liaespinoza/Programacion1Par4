#include <iostream>
#include <string>
#include <fstream>
#include <cstream>

using namespace std;


struct Usuario {
    char usuario[30];
    char contrasena[30];
}

void MenuOpciones (string NombreArchivo);
void RegistrarUsuario (string NombreArchivo);
void IniciarSesion( string NombreArchivo);

int main (){
    string NombreArchivo= "Usuarios.bin";     // no entiendo si le estoy dando el nombre al archivo o porque string buscar porque
    MenuOpciones(NombreArchivo);

    return 0;
}

void MenuOpciones (string NombreArchivo){

    int opcion=0;
    do{

        system ("cls");

        cout << "\tcrushCB"<< endl;
        cout << "\t============" << endl;
        cout << "1. Registrarse "<< endl;
        cout << "2. Iniciar sesion "<< endl;
        cout << "0. Salir"<< endl;
        cout << "Ingrese una opcion: "<< endl;
        cin>> opcion;

        switch (opcion){

            case 1:
            RegistrarUsuario(NombreArchivo);
            break;

            case 2:
            IniciarSesion(NombreArchivo);
            break;

            case 0:
            cout << "Saliendo del sistema"<< endl;
            break;

           default:
            cout<< "Opcion invalida" << endl; // esta parte la cambie a como hace el leon porque no le encuentro sentido y quisera que el me explique
            system ("pause");
            break;
            }
        } while (opcion!=0);

        cout << "Adios"<< endl;
    }

void RegistrarUsuario (string NombreArchivo){

    Usuario persona, aux; // QUE SIGNIFICA AUX
    bool encontrado = false;
    cout << "\tREGISTRO"<< endl;
    cout <<"\t============="<< endl;
    cout << "Ingrese un usuario: ";
    cin<< persona.usuario;
    cout << "Ingrese una clave: ";     // sugerencia para el codigo principal
    cin >> persona.contrasena;


    ifstream lectura;   // QUE SIGNIFICA
    lectura.open (NombreArchivo, ios:: binary);  // UNA ABREVIATURA O QUE SIGNIFICA

    if (lectura.good){
        while (lectura.read((char*)&aux, sizeof(Usuario))){
            if(strcmp (aux.usuario, persona.usuario)==0)    // SIENTO QUE SE QUE HACE PERO ME CONFUNDE EL NOMRBRE DE LAS VARIABLE
            {

                encontrado== true;

            }
        }
        lectura.close();
    }
}
void IniciarSeson( string NombreArchivo);
