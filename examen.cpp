#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

// FUNCIONES
double calcularSubtotal(int cantidad, double precio);
double calcularDescuento(double subtotal, int tipoPago);
double calcularTotal(double subtotal, double descuento);

// PROCEDIMIENTOS
void mostrarMenu();
void registrarVenta();
void mostrarVentas();
void generarReporte();
void buscarPorMonto();

int main() {
    int opcion;

    do {
        mostrarMenu();
        cin >> opcion;
        cin.ignore();

        switch (opcion) {
        case 1:
            registrarVenta();
            break;

        case 2:
            mostrarVentas();
            break;

        case 3:
            generarReporte();
            break;

        case 4:
            buscarPorMonto();
            break;

        case 5:
            cout << "Saliendo del sistema...\n";
            break;

        default:
            cout << "Opcion invalida\n";
        }

    } while (opcion != 5);

    return 0;
}

// ---------------- FUNCIONES ----------------

double calcularSubtotal(int cantidad, double precio) {
    return cantidad * precio;
}

double calcularDescuento(double subtotal, int tipoPago) {
    double descuento = 0;

    if (subtotal >= 500)
        descuento += subtotal * 0.05;

    if (tipoPago == 1 && subtotal >= 300)
        descuento += subtotal * 0.02;

    return descuento;
}

double calcularTotal(double subtotal, double descuento) {
    return subtotal - descuento;
}

// ---------------- PROCEDIMIENTOS ----------------

void mostrarMenu() {
    cout << "\n====== SISTEMA CONTROL DE VENTAS ======\n";
    cout << "1. Registrar venta\n";
    cout << "2. Mostrar ventas\n";
    cout << "3. Generar reporte\n";
    cout << "4. Buscar por monto\n";
    cout << "5. Salir\n";
    cout << "Seleccione opcion: ";
}

void registrarVenta() {
    string cliente, producto, tipoPagoTexto;
    int cantidad, tipoPago;
    double precio, subtotal, descuento, total;

    cout << "\nNombre del cliente: ";
    getline(cin, cliente);

    cout << "Nombre del producto: ";
    getline(cin, producto);

    // VALIDAR CANTIDAD
    while (true) {
        cout << "Cantidad: ";
        cin >> cantidad;

        if (cantidad <= 0) {
            cout << "Cantidad invalida\n";
            continue;
        }
        break;
    }

    // VALIDAR PRECIO
    while (true) {
        cout << "Precio unitario: ";
        cin >> precio;

        if (precio <= 0) {
            cout << "Precio invalido\n";
            continue;
        }
        break;
    }

    // VALIDAR TIPO PAGO
    while (true) {
        cout << "Tipo de pago\n";
        cout << "1. Efectivo\n";
        cout << "2. Tarjeta\n";
        cout << "3. Transferencia\n";
        cout << "Seleccione: ";
        cin >> tipoPago;

        if (tipoPago < 1 || tipoPago > 3) {
            cout << "Tipo invalido\n";
            continue;
        }
        break;
    }

    cin.ignore();

    if (tipoPago == 1) tipoPagoTexto = "Efectivo";
    else if (tipoPago == 2) tipoPagoTexto = "Tarjeta";
    else tipoPagoTexto = "Transferencia";

    subtotal = calcularSubtotal(cantidad, precio);
    descuento = calcularDescuento(subtotal, tipoPago);
    total = calcularTotal(subtotal, descuento);

    ofstream archivo("ventas.txt", ios::app);

    archivo << cliente << ","
            << producto << ","
            << cantidad << ","
            << precio << ","
            << subtotal << ","
            << descuento << ","
            << total << ","
            << tipoPagoTexto << endl;

    archivo.close();

    cout << "Venta registrada correctamente\n";
}

void mostrarVentas() {
    ifstream archivo("ventas.txt");
    string linea;

    cout << "\n====== VENTAS REGISTRADAS ======\n";

    while (getline(archivo, linea)) {
        cout << linea << endl;
    }

    archivo.close();
}

void generarReporte() {
    ifstream archivo("ventas.txt");

    string cliente, producto, tipoPago;
    int cantidad;
    double precio, subtotal, descuento, total;
    char coma;

    int totalVentas = 0;
    int efectivo = 0;
    int tarjeta = 0;
    int transferencia = 0;
    int conDescuento = 0;
    double sumaTotal = 0;

    while (getline(archivo, cliente, ',')) {
        getline(archivo, producto, ',');
        archivo >> cantidad >> coma;
        archivo >> precio >> coma;
        archivo >> subtotal >> coma;
        archivo >> descuento >> coma;
        archivo >> total >> coma;
        getline(archivo, tipoPago);

        totalVentas++;
        sumaTotal += total;

        if (tipoPago == "Efectivo") efectivo++;
        else if (tipoPago == "Tarjeta") tarjeta++;
        else if (tipoPago == "Transferencia") transferencia++;

        if (descuento > 0) conDescuento++;
    }

    archivo.close();

    double promedio = 0;

    if (totalVentas > 0)
        promedio = sumaTotal / totalVentas;

    cout << "\n====== REPORTE GENERAL ======\n";
    cout << "Total ventas: " << totalVentas << endl;
    cout << "Suma total: Q" << sumaTotal << endl;
    cout << "Promedio venta: Q" << promedio << endl;
    cout << "Efectivo: " << efectivo << endl;
    cout << "Tarjeta: " << tarjeta << endl;
    cout << "Transferencia: " << transferencia << endl;
    cout << "Ventas con descuento: " << conDescuento << endl;
}

void buscarPorMonto() {
    ifstream archivo("ventas.txt");

    double monto;
    string cliente, producto, tipoPago;
    int cantidad;
    double precio, subtotal, descuento, total;
    char coma;

    cout << "Ingrese monto minimo: ";
    cin >> monto;

    cout << "\nVentas mayores o iguales a Q" << monto << endl;

    while (getline(archivo, cliente, ',')) {
        getline(archivo, producto, ',');
        archivo >> cantidad >> coma;
        archivo >> precio >> coma;
        archivo >> subtotal >> coma;
        archivo >> descuento >> coma;
        archivo >> total >> coma;
        getline(archivo, tipoPago);

        if (total >= monto) {
            cout << cliente << " - "
                 << producto << " - Q"
                 << total << " - "
                 << tipoPago << endl;
        }
    }

    archivo.close();
}