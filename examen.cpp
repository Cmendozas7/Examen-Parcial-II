//
// Created by mcarl on 26/04/2026.
//
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

// Estructura para una venta
struct Venta {
    int id;
    string producto;
    int cantidad;
    float precio;
    float total;
};

// Prototipos
void menu();
void registrarVenta();
void mostrarVentas();
void reporteTotalVentas();
void buscarVentaPorID();
void eliminarArchivo();

// MAIN
int main() {
    int opcion;

    do {
        menu();
        cin >> opcion;

        switch(opcion) {
            case 1:
                registrarVenta();
                break;
            case 2:
                mostrarVentas();
                break;
            case 3:
                buscarVentaPorID();
                break;
            case 4:
                reporteTotalVentas();
                break;
            case 5:
                eliminarArchivo();
                break;
            case 0:
                cout << "\nSaliendo del programa...\n";
                break;
            default:
                cout << "\nOpcion invalida. Intente de nuevo.\n";
        }

    } while(opcion != 0);

    return 0;
}

// PROCEDIMIENTO PARA MOSTRAR EL MENU
void menu() {
    cout << "\n===============================";
    cout << "\n   SISTEMA DE CONTROL DE VENTAS";
    cout << "\n===============================";
    cout << "\n1. Registrar venta";
    cout << "\n2. Mostrar todas las ventas";
    cout << "\n3. Buscar venta por ID";
    cout << "\n4. Reporte total de ventas";
    cout << "\n5. Eliminar archivo de ventas";
    cout << "\n0. Salir";
    cout << "\n===============================";
    cout << "\nSeleccione una opcion: ";
}

// FUNCION PARA REGISTRAR UNA VENTA
void registrarVenta() {
    Venta v;
    ofstream archivo;

    archivo.open("ventas.txt", ios::app); // append (agregar al final)

    if(archivo.fail()) {
        cout << "\nError al abrir el archivo.\n";
        return;
    }

    cout << "\nIngrese ID de la venta: ";
    cin >> v.id;

    cin.ignore();
    cout << "Ingrese nombre del producto: ";
    getline(cin, v.producto);

    cout << "Ingrese cantidad: ";
    cin >> v.cantidad;

    cout << "Ingrese precio unitario: Q";
    cin >> v.precio;

    v.total = v.cantidad * v.precio;

    // Guardar en archivo
    archivo << v.id << "|" << v.producto << "|" << v.cantidad << "|"
            << v.precio << "|" << v.total << endl;

    archivo.close();

    cout << "\nVenta registrada exitosamente.\n";
}

// PROCEDIMIENTO PARA MOSTRAR TODAS LAS VENTAS
void mostrarVentas() {
    ifstream archivo;
    Venta v;
    string linea;

    archivo.open("ventas.txt", ios::in);

    if(archivo.fail()) {
        cout << "\nNo existe el archivo o no se pudo abrir.\n";
        return;
    }

    cout << "\n================ LISTADO DE VENTAS ================\n";
    cout << left << setw(10) << "ID"
         << setw(20) << "Producto"
         << setw(10) << "Cant"
         << setw(12) << "Precio"
         << setw(12) << "Total" << endl;

    cout << "----------------------------------------------------\n";

    while(getline(archivo, linea)) {
        // Separar datos por el delimitador '|'
        size_t pos = 0;
        string datos[5];
        int i = 0;

        while((pos = linea.find("|")) != string::npos) {
            datos[i++] = linea.substr(0, pos);
            linea.erase(0, pos + 1);
        }
        datos[i] = linea;

        v.id = stoi(datos[0]);
        v.producto = datos[1];
        v.cantidad = stoi(datos[2]);
        v.precio = stof(datos[3]);
        v.total = stof(datos[4]);

        cout << left << setw(10) << v.id
             << setw(20) << v.producto
             << setw(10) << v.cantidad
             << setw(12) << v.precio
             << setw(12) << v.total << endl;
    }

    archivo.close();
}

// FUNCION PARA BUSCAR UNA VENTA POR ID
void buscarVentaPorID() {
    ifstream archivo;
    string linea;
    int idBuscado;
    bool encontrado = false;

    archivo.open("ventas.txt", ios::in);

    if(archivo.fail()) {
        cout << "\nNo existe el archivo o no se pudo abrir.\n";
        return;
    }

    cout << "\nIngrese el ID de la venta a buscar: ";
    cin >> idBuscado;

    while(getline(archivo, linea)) {
        size_t pos = 0;
        string datos[5];
        int i = 0;
        string copia = linea;

        while((pos = copia.find("|")) != string::npos) {
            datos[i++] = copia.substr(0, pos);
            copia.erase(0, pos + 1);
        }
        datos[i] = copia;

        int id = stoi(datos[0]);

        if(id == idBuscado) {
            cout << "\nVenta encontrada:\n";
            cout << "ID: " << datos[0] << endl;
            cout << "Producto: " << datos[1] << endl;
            cout << "Cantidad: " << datos[2] << endl;
            cout << "Precio: Q" << datos[3] << endl;
            cout << "Total: Q" << datos[4] << endl;

            encontrado = true;
            break;
        }
    }

    if(!encontrado) {
        cout << "\nNo se encontro ninguna venta con ese ID.\n";
    }

    archivo.close();
}

// PROCEDIMIENTO PARA GENERAR REPORTE DE TOTAL DE VENTAS
void reporteTotalVentas() {
    ifstream archivo;
    string linea;
    float sumaTotal = 0;
    int totalProductos = 0;

    archivo.open("ventas.txt", ios::in);

    if(archivo.fail()) {
        cout << "\nNo existe el archivo o no se pudo abrir.\n";
        return;
    }

    while(getline(archivo, linea)) {
        size_t pos = 0;
        string datos[5];
        int i = 0;

        while((pos = linea.find("|")) != string::npos) {
            datos[i++] = linea.substr(0, pos);
            linea.erase(0, pos + 1);
        }
        datos[i] = linea;

        int cantidad = stoi(datos[2]);
        float total = stof(datos[4]);

        totalProductos += cantidad;
        sumaTotal += total;
    }

    archivo.close();

    cout << "\n=========== REPORTE GENERAL ===========\n";
    cout << "Cantidad total de productos vendidos: " << totalProductos << endl;
    cout << "Monto total vendido: Q" << fixed << setprecision(2) << sumaTotal << endl;
    cout << "======================================\n";
}

// PROCEDIMIENTO PARA ELIMINAR ARCHIVO
void eliminarArchivo() {
    int opcion;
    cout << "\n¿Seguro que desea eliminar el archivo ventas.txt?";
    cout << "\n1. SI";
    cout << "\n2. NO";
    cout << "\nSeleccione: ";
    cin >> opcion;

    if(opcion == 1) {
        if(remove("ventas.txt") == 0) {
            cout << "\nArchivo eliminado exitosamente.\n";
        } else {
            cout << "\nNo se pudo eliminar el archivo o no existe.\n";
        }
    } else {
        cout << "\nOperacion cancelada.\n";
    }
}