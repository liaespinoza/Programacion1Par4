// Materia: Programación I, Paralelo 4

// Autor: Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 28/10/2026

#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>

using namespace std;

struct structPizza
{
    int codigo;
    char nombre[30];
    char tipo[20];
    char tamano[20];
    double precio;
};

void Menu();
void AdicionarPizza();
void ListadoPizzas();
void ModificarPrecio();
void EliminarPizza();
void AdicionarVentaPizza();

int main(){
    Menu();
    return 0;
}

void Menu(){
    int opcion = 0;
    do {
        cout << "===== MENU PIZZERIA ELIS =====" << endl;
        cout << "1. Adicionar Pizza" << endl;
        cout << "2. Listado de Pizzas" << endl;
        cout << "3. Modificar el precio de la Pizza segun el codigo" << endl;
        cout << "4. Eliminar una Pizza" << endl;
        cout << "5. Adicionar Venta de Pizzas" << endl;
        cout << "6. Salir" << endl;

        cin >> opcion;
        cin.ignore();

        switch(opcion){
            case 1: {
                AdicionarPizza();
                break;
            }
            case 2: {
                ListadoPizzas();
                break;
            }
            case 3: {
                ModificarPrecio();
                break;
            }
            case 4: {
                EliminarPizza();
                break;
            }
            case 5: {
                AdicionarVentaPizza();
                break;
            }
            case 6: {
                cout << "Saliendo del sistema" << endl;
                break;
            }
            default: {
                cout << "Opcion invalida" << endl;
                break;
            }
        }
    } while (opcion != 6);
}

void AdicionarPizza(){
    structPizza pizza;
    structPizza nueva;

    cout << "Ingrese el codigo de la pizza: " << endl;
    cin >> nueva.codigo;
    cin.ignore();
    cout << "Ingrese el nombre de la pizza: " << endl;
    cin.getline(nueva.nombre, 30);
    cout << "Ingrese el tipo (TRADICIONAL o ESPECIAL): " << endl;
    cin.getline(nueva.tipo, 20);
    cout << "Ingrese el tamano (XS, MEDIANA, GRANDE, FAMILIAR, INTERMINABLE): " << endl;
    cin.getline(nueva.tamano, 20);
    cout << "Ingrese el precio base: " << endl;
    cin >> nueva.precio;
    cin.ignore();

    if (strcmp(nueva.tipo, "ESPECIAL") == 0){
        nueva.precio = nueva.precio * 1.10;
    }

    bool existe = false;
    ifstream archivo("PIZZAS.BIN", ios::binary);
    while (archivo.read((char*)&pizza, sizeof(pizza))){
        if (pizza.codigo == nueva.codigo && strcmp(pizza.tamano, nueva.tamano) == 0){
            existe = true;
        }
    }
    archivo.close();

    if (existe == false){
        ofstream archivoSalida("PIZZAS.BIN", ios::binary | ios::app);
        archivoSalida.write((char*)&nueva, sizeof(nueva));
        archivoSalida.close();

        cout << "Pizza registrada correctamente" << endl;
    } else {
        cout << "La pizza ya existe" << endl;
    }
}

void ListadoPizzas(){
    structPizza pizza;

    ifstream archivo("PIZZAS.BIN", ios::binary);

    cout << "CODIGO\tNOMBRE\t\tTIPO\t\tTAMANO\t\tPRECIO\tCANTIDAD\tTOTAL" << endl;

    while (archivo.read((char*)&pizza, sizeof(pizza))){
        int cantidadVendida = 0;

        ifstream archivoVentas("VENTAS_PIZZAS.TXT");
        char ci[20];
        char codTexto[20];
        char tamVenta[20];
        char cantTexto[20];

        while (archivoVentas.getline(ci, 20, ';')){
            archivoVentas.getline(codTexto, 20, ';');
            archivoVentas.getline(tamVenta, 20, ';');
            archivoVentas.getline(cantTexto, 20);

            int codVenta = atoi(codTexto);
            int cantVenta = atoi(cantTexto);

            if (codVenta == pizza.codigo && strcmp(pizza.tamano, tamVenta) == 0){
                cantidadVendida = cantidadVendida + cantVenta;
            }
        }
        archivoVentas.close();

        double total = cantidadVendida * pizza.precio;

        cout << pizza.codigo << "\t"
             << pizza.nombre << "\t\t"
             << pizza.tipo << "\t"
             << pizza.tamano << "\t\t"
             << pizza.precio << "\t"
             << cantidadVendida << "\t\t"
             << total << endl;
    }

    archivo.close();
}

void ModificarPrecio(){
    structPizza pizza;
    int codigoBuscado;
    bool encontrado = false;

    cout << "Ingrese el codigo de la pizza a modificar: " << endl;
    cin >> codigoBuscado;
    cin.ignore();

    ifstream archivo("PIZZAS.BIN", ios::binary);
    ofstream archivoTemp("TEMP_PIZZAS.BIN", ios::binary);

    while (archivo.read((char*)&pizza, sizeof(pizza))){
        if (pizza.codigo == codigoBuscado){
            encontrado = true;
            double nuevoPrecio;
            cout << "Ingrese el nuevo precio base para " << pizza.nombre << " (" << pizza.tamano << "): " << endl;
            cin >> nuevoPrecio;
            cin.ignore();

            if (strcmp(pizza.tipo, "ESPECIAL") == 0){
                pizza.precio = nuevoPrecio * 1.10;
            } else {
                pizza.precio = nuevoPrecio;
            }
        }
        archivoTemp.write((char*)&pizza, sizeof(pizza));
    }

    archivo.close();
    archivoTemp.close();

    remove("PIZZAS.BIN");
    rename("TEMP_PIZZAS.BIN", "PIZZAS.BIN");

    if (encontrado == true){
        cout << "Precio modificado correctamente" << endl;
    } else {
        cout << "Pizza no encontrada" << endl;
    }
}

void EliminarPizza(){
    structPizza pizza;
    int codigoEliminar;
    bool encontrado = false;

    cout << "Ingrese el codigo de la pizza a eliminar: " << endl;
    cin >> codigoEliminar;
    cin.ignore();

    ifstream archivo("PIZZAS.BIN", ios::binary);
    ofstream archivoTemp("TEMP_PIZZAS.BIN", ios::binary);

    while (archivo.read((char*)&pizza, sizeof(pizza))){
        if (pizza.codigo == codigoEliminar){
            encontrado = true;
        } else {
            archivoTemp.write((char*)&pizza, sizeof(pizza));
        }
    }

    archivo.close();
    archivoTemp.close();

    remove("PIZZAS.BIN");
    rename("TEMP_PIZZAS.BIN", "PIZZAS.BIN");

    if (encontrado == true){
        cout << "Pizza eliminada correctamente" << endl;
    } else {
        cout << "Pizza no encontrada" << endl;
    }
}

void AdicionarVentaPizza(){
    structPizza pizza;
    char ci[15];
    int codigoPizza;
    char tamano[20];
    int cantidad;

    cout << "Ingrese el carnet del cliente: " << endl;
    cin.getline(ci, 15);
    cout << "Ingrese el codigo de la pizza: " << endl;
    cin >> codigoPizza;
    cin.ignore();
    cout << "Ingrese el tamano de la pizza: " << endl;
    cin.getline(tamano, 20);
    cout << "Ingrese la cantidad de pizzas vendidas: " << endl;
    cin >> cantidad;
    cin.ignore();

    bool existe = false;
    ifstream archivo("PIZZAS.BIN", ios::binary);
    while (archivo.read((char*)&pizza, sizeof(pizza))){
        if (pizza.codigo == codigoPizza && strcmp(pizza.tamano, tamano) == 0){
            existe = true;
        }
    }
    archivo.close();

    if (existe == true){
        ofstream archivoVentas("VENTAS_PIZZAS.TXT", ios::app);
        archivoVentas << ci << ";" << codigoPizza << ";" << tamano << ";" << cantidad << endl;
        archivoVentas.close();

        cout << "Venta registrada correctamente" << endl;
    } else {
        cout << "La pizza no existe" << endl;
    }
}
