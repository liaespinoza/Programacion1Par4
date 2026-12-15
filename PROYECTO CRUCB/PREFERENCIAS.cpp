#include <iostream>
#include <fstream>
#include "preferencias.h"

using namespace std;

bool tienePreferencias(int idUsuario)
{
    Preferencias aux;
    bool encontrado = false;

    ifstream archivo;
    archivo.open("Preferencias.bin", ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Preferencias)))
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

bool obtenerPreferencias(int idUsuario, Preferencias &p)
{
    Preferencias aux;
    bool encontrado = false;

    ifstream archivo;
    archivo.open("Preferencias.bin", ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Preferencias)))
        {
            if (aux.idUsuario == idUsuario && aux.eliminado == false)
            {
                p = aux;
                encontrado = true;
            }
        }

        archivo.close();
    }

    return encontrado;
}

bool registrarPreferencias(int idUsuario)
{
    Preferencias persona;

    if (tienePreferencias(idUsuario))
    {
        cout << "Ya tienes preferencias registradas." << endl;
        return false;
    }

    persona.idUsuario = idUsuario;
    persona.eliminado = false;

    cout << "Edad minima: ";
    cin >> persona.edadMinima;

    cout << "Edad maxima: ";
    cin >> persona.edadMaxima;

    if (persona.edadMinima <= 0 || persona.edadMaxima < persona.edadMinima)
    {
        cout << "El rango de edades no es valido." << endl;
        return false;
    }

    ofstream archivo;
    archivo.open("Preferencias.bin", ios::binary | ios::app);

    if (archivo.good())
    {
        archivo.write((char*)&persona, sizeof(Preferencias));
        archivo.close();

        cout << "Preferencias registradas correctamente." << endl;
        return true;
    }

    cout << "No se pudo abrir el archivo." << endl;
    return false;
}


bool modificarPreferencias(int idUsuario)
{
    Preferencias aux;
    bool encontrado = false;

    fstream archivo;
    archivo.open("Preferencias.bin", ios::in | ios::out | ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Preferencias)))
        {
            if (aux.idUsuario == idUsuario && aux.eliminado == false)
            {
                encontrado = true;

                cout << "Nueva edad minima: ";
                cin >> aux.edadMinima;

                cout << "Nueva edad maxima: ";
                cin >> aux.edadMaxima;

                if (aux.edadMinima > 0 && aux.edadMaxima >= aux.edadMinima)
                {
                    archivo.seekp(-static_cast<int>(sizeof(Preferencias)), ios::cur);
                    archivo.write((char*)&aux, sizeof(Preferencias));
                    cout << "Preferencias modificadas." << endl;
                }
                else
                {
                    cout << "El rango de edades no es valido." << endl;
                }

                break;
            }
        }

        archivo.close();
    }

    if (encontrado == false)
    {
        cout << "No se encontraron preferencias." << endl;
    }

    return encontrado;
}

