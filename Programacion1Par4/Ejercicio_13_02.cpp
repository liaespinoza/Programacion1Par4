// Materia: Programación I, Paralelo 4

// Autor: Lia Catalina Espinoza Estrada

// Carrera del estudiante: Ing mecatronica

// Fecha creación: 28/10/2026

#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>

using namespace std;

struct structProducto
{
    int codigo;
    char nombre[40];
    int cantidadInicial;
    double precioUnitario;
};

void Menu();
void AdicionarProducto();
void ListadoProductos();
void BuscarProducto();
void ModificarProducto();
void AdicionarVentas();

int main(){
    Menu();
    return 0;
}

void Menu(){
    int opcion = 0;
    do {
        cout << "===== MENU FARMACIAS CHAVEZ =====" << endl;
        cout << "1. Adicionar Producto" << endl;
        cout << "2. Listado de Productos" << endl;
        cout << "3. Buscar un producto por codigo" << endl;
        cout << "4. Modificar un producto" << endl;
        cout << "5. Adicionar ventas del producto" << endl;
        cout << "6. Salir" << endl;

        cin >> opcion;
        cin.ignore();

        switch(opcion){
            case 1: {
                AdicionarProducto();
                break;
            }
            case 2: {
                ListadoProductos();
                break;
            }
            case 3: {
                BuscarProducto();
                break;
            }
            case 4: {
                ModificarProducto();
                break;
            }
            case 5: {
                AdicionarVentas();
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

void AdicionarProducto(){
    structProducto producto;
    structProducto nuevo;

    cout << "Ingrese el codigo del producto: " << endl;
    cin >> nuevo.codigo;
    cin.ignore();
    cout << "Ingrese el nombre del producto: " << endl;
    cin.getline(nuevo.nombre, 40);
    cout << "Ingrese la cantidad inicial: " << endl;
    cin >> nuevo.cantidadInicial;
    cout << "Ingrese el precio unitario: " << endl;
    cin >> nuevo.precioUnitario;
    cin.ignore();

    bool existe = false;

    ifstream archivo("PRODUCTOS.BIN", ios::binary);
    while (archivo.read((char*)&producto, sizeof(producto))){
        if (producto.codigo == nuevo.codigo){
            existe = true;
        }
    }
    archivo.close();

    if (existe == false){
        ofstream archivoSalida("PRODUCTOS.BIN", ios::binary | ios::app);
        archivoSalida.write((char*)&nuevo, sizeof(nuevo));
        archivoSalida.close();

        cout << "El producto fue registrado correctamente" << endl;
    } else {
        cout << "El producto ya existe" << endl;
    }
}

void ListadoProductos(){
    structProducto producto;

    ifstream archivo("PRODUCTOS.BIN", ios::binary);

    cout << "CODIGO\tNOMBRE PRODUCTO\tCANTIDAD INICIAL\tPRECIO\tCANTIDAD VENDIDA\tTOTAL" << endl;

    while (archivo.read((char*)&producto, sizeof(producto))){
        int cantidadVendida = 0;

        ifstream archivoVentas("VENTAS.txt");
        char ci[20];
        char nombreCliente[40];
        char codTexto[20];
        char cantTexto[20];

        while (archivoVentas.getline(ci, 20, ';')){
            archivoVentas.getline(nombreCliente, 40, ';');
            archivoVentas.getline(codTexto, 20, ';');
            archivoVentas.getline(cantTexto, 20);

            int codVenta = atoi(codTexto);
            int cantVenta = atoi(cantTexto);

            if (codVenta == producto.codigo){
                cantidadVendida = cantidadVendida + cantVenta;
            }
        }
        archivoVentas.close();

        double total = cantidadVendida * producto.precioUnitario;

        cout << producto.codigo << "\t"
             << producto.nombre << "\t\t"
             << producto.cantidadInicial << "\t\t\t"
             << producto.precioUnitario << "\t"
             << cantidadVendida << "\t\t\t"
             << total << endl;
    }

    archivo.close();
}

void BuscarProducto(){
    structProducto producto;
    int codigoBuscado;
    bool encontrado = false;

    cout << "Ingrese el codigo del producto a buscar: " << endl;
    cin >> codigoBuscado;
    cin.ignore();

    ifstream archivo("PRODUCTOS.BIN", ios::binary);
    while (archivo.read((char*)&producto, sizeof(producto))){
        if (producto.codigo == codigoBuscado){
            encontrado = true;
            cout << "================" << endl;
            cout << "Codigo: " << producto.codigo << endl;
            cout << "Nombre: " << producto.nombre << endl;
            cout << "Cantidad Inicial: " << producto.cantidadInicial << endl;
            cout << "Precio Unitario: " << producto.precioUnitario << endl;
        }
    }
    archivo.close();

    if (encontrado == false){
        cout << "Producto no encontrado" << endl;
    }
}

void ModificarProducto(){
    structProducto producto;
    int codigoBuscado;
    bool encontrado = false;

    cout << "Ingrese el codigo del producto a modificar: " << endl;
    cin >> codigoBuscado;
    cin.ignore();

    ifstream archivo("PRODUCTOS.BIN", ios::binary);
    ofstream archivoTemp("TEMP.BIN", ios::binary);

    while (archivo.read((char*)&producto, sizeof(producto))){
        if (producto.codigo == codigoBuscado){
            encontrado = true;
            cout << "Ingrese el nuevo nombre del producto: " << endl;
            cin.getline(producto.nombre, 40);
            cout << "Ingrese la nueva cantidad inicial: " << endl;
            cin >> producto.cantidadInicial;
            cout << "Ingrese el nuevo precio unitario: " << endl;
            cin >> producto.precioUnitario;
            cin.ignore();
        }
        archivoTemp.write((char*)&producto, sizeof(producto));
    }

    archivo.close();
    archivoTemp.close();

    remove("PRODUCTOS.BIN");
    rename("TEMP.BIN", "PRODUCTOS.BIN");

    if (encontrado == true){
        cout << "Producto modificado correctamente" << endl;
    } else {
        cout << "Producto no encontrado" << endl;
    }
}

void AdicionarVentas(){
    structProducto producto;
    char ci[15];
    char nombreCliente[40];
    int codigoProd;
    int cantidad;

    cout << "Ingrese el CI del cliente: " << endl;
    cin.getline(ci, 15);
    cout << "Ingrese el nombre del cliente: " << endl;
    cin.getline(nombreCliente, 40);
    cout << "Ingrese el codigo del producto comprado: " << endl;
    cin >> codigoProd;
    cout << "Ingrese la cantidad comprada: " << endl;
    cin >> cantidad;
    cin.ignore();

    bool existe = false;
    ifstream archivo("PRODUCTOS.BIN", ios::binary);
    while (archivo.read((char*)&producto, sizeof(producto))){
        if (producto.codigo == codigoProd){
            existe = true;
        }
    }
    archivo.close();

    if (existe == true){
        ofstream archivoVentas("VENTAS.txt", ios::app);
        archivoVentas << ci << "; " << nombreCliente << "; " << codigoProd << "; " << cantidad << endl;
        archivoVentas.close();

        cout << "Venta registrada correctamente" << endl;
    } else {
        cout << "El codigo del producto no existe" << endl;
    }
}
