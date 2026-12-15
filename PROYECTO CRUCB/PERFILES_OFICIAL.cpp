#include <iostream>
#include <fstream> // para leer y escribir en el archivo
#include <string>
#include <cstring>
#include "perfiles.h" //Incluimos nuestro propio archivo de encabezado.

using namespace std;


string ListaIntereses[8] =
{
    "Musica",
    "Deportes",
    "Viajes",
    "Lectura",
    "Cine",
    "Tecnologia",
    "Arte",
    "Naturaleza"
};



bool tienePerfil(int idUsuario)
{
    Perfil aux; // es una estructura auxiliar donde se carga temporalmente cada perfil leido del archivo.
    bool encontrado = false; // falso porque no se sabe si ya existe

    ifstream archivo;  // RECUERDA SOLO LECTURAA
    archivo.open("Perfiles.bin", ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Perfil)))
        {
            if (aux.idUsuario == idUsuario && aux.eliminado == false)
            {
                encontrado = true;
            }
        }

        archivo.close();
    }

    return encontrado;
}


void registrarPerfil(int idUsuario)
{
    Perfil persona;

    if (tienePerfil(idUsuario))
    {
        cout << "Ya tienes un perfil registrado." << endl;
    }
    else
    {
        persona.idUsuario = idUsuario; // identificacion del usuario
        persona.eliminado = false;
        persona.cantidadIntereses = 0;

        for (int i = 0; i < 3; i++) // Inicializar las tres posiciones del arreglo
        {
            persona.intereses[i] = 0;
        }

        cout << "\nREGISTRO DE PERFIL" << endl;

        bool descripcionValida = false;

        do
        {
            cout << "Ingrese una descripcion (maximo 120 caracteres): ";
            cin.getline(persona.descripcion, 121);

            if (cin.fail()) // Destraba el teclado y limpia la basura que sobro en 
            // el bufer cuando el usuario se pasa del limite de caracteres y 
            // cin se bloquea por el error.
            {
                cin.clear();
                cin.ignore(10000, '\n');

                cout << "La descripcion es demasiado larga." << endl;
            }
            else
            {
                descripcionValida = true;
            }

        } while (descripcionValida == false);

        int opcion = 0;

        cout << "\nPuede seleccionar hasta 3 intereses." << endl;
        cout << "Ingrese 0 cuando termine." << endl;

        do
        {
            cout << "\nINTERESES" << endl;

            for (int i = 0; i < 8; i++)
            {
                cout << i + 1 << ". " << ListaIntereses[i] << endl;
            }

            cout << "Seleccione un interes: ";
            cin >> opcion;

            if (opcion >= 1 && opcion <= 8)
            {
                bool repetido = false;

                for (int i = 0; i < persona.cantidadIntereses; i++)
                {
                    if (persona.intereses[i] == opcion)
                    {
                        repetido = true;
                    }
                }

                if (repetido == false)
                {
                    persona.intereses[persona.cantidadIntereses] = opcion; // cantidad de intereses indica en que posicion se va a guardar y al irse sumando va de 0, 1 y asi sucesivamente
                    persona.cantidadIntereses++;

                    cout << "Interes agregado correctamente." << endl;
                }
                else
                {
                    cout << "Ya seleccionaste ese interes." << endl;
                }
            }
            else if (opcion != 0)
            {
                cout << "Opcion no valida." << endl;
            }

        } while (opcion != 0 && persona.cantidadIntereses < 3);

        ofstream archivo;

        archivo.open("Perfiles.bin", ios::binary | ios::app);

        if (archivo.good()) // Este if comprueba que se puede abrir el archivo y trabajar con el
        {
            archivo.write((char*)&persona, sizeof(Perfil));// guarda toda la estructura de persona en el archivo

            if (archivo.good()) //Este segundo if comprueba si la escritura se realizo sin que el flujo de archivo haya registrado un error.
            {
                cout << "Perfil registrado correctamente." << endl;
            }
            else
            {
                cout << "Error al guardar el perfil." << endl;
            }

            archivo.close();
        }
        else
        {
            cout << "No se pudo abrir el archivo." << endl;
        }
    }
}

bool verPerfil(int idUsuario)
{
    Perfil aux; //
    bool encontrado = false;

    ifstream archivo;
    archivo.open("Perfiles.bin", ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Perfil)))
        {
            if (aux.idUsuario == idUsuario && aux.eliminado == false) // si el id del archivo y aux coinciden y no esta eliminado
            {
                encontrado = true;

                cout<< endl;
                cout << "==== MI PERFIL ====  " << endl;
                cout << "Descripcion: " << aux.descripcion << endl;
                cout << "Intereses:" << endl;

                for (int i = 0; i < aux.cantidadIntereses; i++)
                {
                    cout << intereses[aux.intereses[i] - 1] << endl; // se resta 1 porque el usuario inrgesa usando 1 como primer digito sin considerar al 0
                }
            }
        }

        archivo.close();
    }

    if (encontrado == false)
    {
        cout << "No tienes un perfil registrado." << endl;
    }

    return encontrado;
}


// LA FUNCION DE MODIFICAR PERFIL NO ESTA CORREGIDA

bool modificarPerfil(int idUsuario)
{
    Perfil aux;
    bool encontrado = false;
    streampos posicion;

    fstream archivo;
    archivo.open("Perfiles.bin", ios::in | ios::out | ios::binary);

    if (archivo.good())
    {
        while (encontrado == false && archivo.good())
        {
            posicion = archivo.tellg();

            if (archivo.read((char*)&aux, sizeof(Perfil)))
            {
                if (aux.idUsuario == idUsuario && aux.eliminado == false)
                {
                    encontrado = true;

                    cout << "\nMODIFICAR PERFIL" << endl;

                    bool descripcionValida = false;

                    do
                    {
                        cout << "Ingrese la nueva descripcion (maximo 120 caracteres): ";
                        cin.getline(aux.descripcion, 121);

                        if (cin.fail())
                        {
                            cin.clear();
                            cin.ignore(10000, '\n');

                            cout << "La descripcion es demasiado larga." << endl;
                        }
                        else
                        {
                            descripcionValida = true;
                        }

                    } while (descripcionValida == false);

                    aux.cantidadIntereses = 0;

                    for (int i = 0; i < 3; i++)
                    {
                        aux.intereses[i] = 0;
                    }

                    int opcion = 0;

                    cout << "\nPuede seleccionar hasta 3 intereses." << endl;
                    cout << "Ingrese 0 cuando termine." << endl;

                    do
                    {
                        cout << "\nINTERESES" << endl;

                        for (int i = 0; i < 8; i++)
                        {
                            cout << i + 1 << ". " << ListaIntereses[i] << endl;
                        }

                        cout << "Seleccione un interes: ";
                        cin >> opcion;

                        if (opcion >= 1 && opcion <= 8)
                        {
                            bool repetido = false;

                            for (int i = 0; i < aux.cantidadIntereses; i++)
                            {
                                if (aux.intereses[i] == opcion)
                                {
                                    repetido = true;
                                }
                            }

                            if (repetido == false)
                            {
                                aux.intereses[aux.cantidadIntereses] = opcion;
                                aux.cantidadIntereses++;

                                cout << "Interes agregado correctamente." << endl;
                            }
                            else
                            {
                                cout << "Ya seleccionaste ese interes." << endl;
                            }
                        }
                        else if (opcion != 0)
                        {
                            cout << "Opcion no valida." << endl;
                        }

                    } while (opcion != 0 && aux.cantidadIntereses < 3);

                    archivo.seekp(posicion);
                    archivo.write((char*)&aux, sizeof(Perfil));

                    if (archivo.good())
                    {
                        cout << "Perfil modificado correctamente." << endl;
                    }
                    else
                    {
                        cout << "Error al guardar los cambios." << endl;
                        encontrado = false;
                    }
                }
            }
        }

        archivo.close();
    }
    else
    {
        cout << "No se pudo abrir el archivo." << endl;
    }

    if (encontrado == false)
    {
        cout << "No se encontro un perfil para modificar." << endl;
    }

    return encontrado;
}