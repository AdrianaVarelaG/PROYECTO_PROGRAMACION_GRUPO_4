#ifndef UTILIDADES_H
#define UTILIDADES_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <cstring>   
#include <cstdio>   
#include "Estructuras.h"
using namespace std;

// ------------------------- Constantes --------------------------
const int    DIAS_PRESTAMO = 7;      // plazo normal de un prestamo (dias)
const double MULTA_POR_DIA = 2.0;    // Bs por cada dia de retraso

const string ARCHIVO_LIBROS    = "Libros.bin";
const string ARCHIVO_CLIENTES  = "Clientes.bin";
const string ARCHIVO_PRESTAMOS = "Prestamos.bin";

//const lo usamos para que  la variables no se modifiquen por erros y para gilizar el programa


// Lectura de datos
int LeerEntero(string mensaje);

// Fechas
bool EsBisiesto(int anio);
int DiasDelMes(int mes, int anio);
bool FechaValida(Fecha f);
int FechaADias(Fecha f);
Fecha SumarDias(Fecha f, int dias);
Fecha FechaHoy();
string FechaTexto(Fecha f);
Fecha LeerFecha(string mensaje);

// Multas
double CalcularMulta(Prestamo p, Fecha fechaEntrega);
double MultaDePrestamo(Prestamo p);

// Archivos binarios
vector<Libro> CargarLibros(string NombreArchivo);
vector<Cliente> CargarClientes(string NombreArchivo);
vector<Prestamo> CargarPrestamos(string NombreArchivo);
bool ActualizarLibro(string NombreArchivo, int posicion, Libro lib);
bool ActualizarPrestamo(string NombreArchivo, int posicion, Prestamo p);
bool GuardarPrestamo(string NombreArchivo, Prestamo p);

// Busquedas en los vectores
int IndiceLibro(vector<Libro>& lista, int codigo);
int IndiceCliente(vector<Cliente>& lista, int carnet);
string NombreDeCliente(vector<Cliente>& lista, int carnet);
string TituloDeLibro(vector<Libro>& lista, int codigo);

// ------------------------- Lectura de datos --------------------
// Lee un numero entero; si se escribe una letra vuelve a pedirlo
int LeerEntero(string mensaje) {
    int numero;
    cout << mensaje;
    cin >> numero;
    while (cin.fail()) {
        if (cin.eof()) {
            exit(0);
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "  Valor no válido, intente de nuevo: ";
        cin >> numero;
    }
    cin.ignore(1000, '\n');
    return numero;
}

// ------------------------- Fechas ------------------------------
bool EsBisiesto(int anio) {
    if (anio % 400 == 0) {
        return true;
    }
    if (anio % 100 == 0) {
        return false;
    }
    return anio % 4 == 0;
}

int DiasDelMes(int mes, int anio) {
    if (mes == 2) {
        if (EsBisiesto(anio)) {
            return 29;
        }
        else {
            return 28;
        }
    }
    if (mes == 4 || mes == 6 || mes == 9 || mes == 11) {
        return 30;
    }
    return 31;
}

bool FechaValida(Fecha f) {
    if (f.anio < 1900 || f.anio > 2200) {
        return false;
    }
    if (f.mes < 1 || f.mes > 12) {
        return false;
    }
    if (f.dia < 1 || f.dia > DiasDelMes(f.mes, f.anio)) {
        return false;
    }
    return true;
}

// Cuenta los dias que pasaron desde el 01/01/1900 hasta la fecha (sirve para restar fechas)
int FechaADias(Fecha f) {
    int total = 0;
    for (int a = 1900; a < f.anio; a++) {
        if (EsBisiesto(a)) {
            total = total + 366;
        }
        else {
            total = total + 365;
        }
    }
    for (int m = 1; m < f.mes; m++) {
        total = total + DiasDelMes(m, f.anio);
    }
    total = total + f.dia;
    return total;
}

Fecha SumarDias(Fecha f, int dias) {
    f.dia = f.dia + dias;
    while (f.dia > DiasDelMes(f.mes, f.anio)) {
        f.dia = f.dia - DiasDelMes(f.mes, f.anio);
        f.mes++;
        if (f.mes > 12) {
            f.mes = 1;
            f.anio++;
        }
    }
    return f;
}

Fecha FechaHoy() {
    time_t ahora = time(0);
    tm* local = localtime(&ahora);
    Fecha f;
    f.anio = local->tm_year + 1900;
    f.mes = local->tm_mon + 1;
    f.dia = local->tm_mday;
    return f;
}

string FechaTexto(Fecha f) {
    string dia = to_string(f.dia);
    string mes = to_string(f.mes);
    if (f.dia < 10) {
        dia = "0" + dia;
    }
    if (f.mes < 10) {
        mes = "0" + mes;
    }
    return dia + "/" + mes + "/" + to_string(f.anio);
}

// Pregunta si se usa la fecha de hoy; si no, pide dia, mes y año
Fecha LeerFecha(string mensaje) {
    Fecha f;
    char opcion = 'N';
    cout << mensaje << " - ¿usar la fecha de hoy? (S/N): ";
    cin >> opcion;
    cin.ignore(1000, '\n');

    if (opcion == 'S' || opcion == 's') {
        return FechaHoy();
    }
    f.dia = LeerEntero("  Día: ");
    f.mes = LeerEntero("  Mes: ");
    f.anio = LeerEntero("  Año: ");
    while (!FechaValida(f)) {
        cout << "  Fecha no válida, ingrésela de nuevo." << endl;
        f.dia = LeerEntero("  Día: ");
        f.mes = LeerEntero("  Mes: ");
        f.anio = LeerEntero("  Año: ");
    }
    return f;
}

// ------------------------- Multas ------------------------------
// Multa si el libro se entrega en la fecha "fechaEntrega"
double CalcularMulta(Prestamo p, Fecha fechaEntrega) {
    int retraso = FechaADias(fechaEntrega) - FechaADias(p.fechaLimite);
    if (retraso > 0) {
        return retraso * MULTA_POR_DIA;
    }
    return 0;
}

// Multa de un prestamo: la guardada si ya se devolvio, o la acumulada hasta hoy si sigue activo
double MultaDePrestamo(Prestamo p) {
    if (p.devuelto) {
        return p.Multa;
    }
    return CalcularMulta(p, FechaHoy());
}

// ------------------------- Archivos binarios (fstream) ---------
// El registro numero "i" del archivo esta en la posicion i * sizeof(registro)
vector<Libro> CargarLibros(string NombreArchivo) {
    vector<Libro> lista;
    Libro aux;
    fstream archivo;
    archivo.open(NombreArchivo.c_str(), ios::in | ios::binary);

    if (archivo.good()) {
        while (archivo.read((char*) &aux, sizeof(Libro))) {
            lista.push_back(aux);
        }
        archivo.close();
    }
    return lista;
}

vector<Cliente> CargarClientes(string NombreArchivo) {
    vector<Cliente> lista;
    Cliente aux;
    fstream archivo;
    archivo.open(NombreArchivo.c_str(), ios::in | ios::binary);

    if (archivo.good()) {
        while (archivo.read((char*) &aux, sizeof(Cliente))) {
            lista.push_back(aux);
        }
        archivo.close();
    }
    return lista;
}

vector<Prestamo> CargarPrestamos(string NombreArchivo) {
    vector<Prestamo> lista;
    Prestamo aux;
    fstream archivo;
    archivo.open(NombreArchivo.c_str(), ios::in | ios::binary);

    if (archivo.good()) {
        while (archivo.read((char*) &aux, sizeof(Prestamo))) {
            lista.push_back(aux);
        }
        archivo.close();
    }
    return lista;
}

// Sobrescribe un libro en su misma posicion del archivo (seekp)
bool ActualizarLibro(string NombreArchivo, int posicion, Libro lib) {
    fstream archivo;
    archivo.open(NombreArchivo.c_str(), ios::in | ios::out | ios::binary);

    if (archivo.good()) {
        archivo.seekp((int)(posicion * sizeof(Libro)), ios::beg);
        archivo.write((char*) &lib, sizeof(Libro));
        archivo.close();
        return true;
    }
    return false;
}

// Sobrescribe un prestamo en su misma posicion del archivo (seekp)
bool ActualizarPrestamo(string NombreArchivo, int posicion, Prestamo p) {
    fstream archivo;
    archivo.open(NombreArchivo.c_str(), ios::in | ios::out | ios::binary);

    if (archivo.good()) {
        archivo.seekp((int)(posicion * sizeof(Prestamo)), ios::beg);
        archivo.write((char*) &p, sizeof(Prestamo));
        archivo.close();
        return true;
    }
    return false;
}

// Agrega un prestamo al final del archivo
bool GuardarPrestamo(string NombreArchivo, Prestamo p) {
    fstream archivo;
    archivo.open(NombreArchivo.c_str(), ios::out | ios::app | ios::binary);

    if (archivo.good()) {
        archivo.write((char*) &p, sizeof(Prestamo));
        archivo.close();
        return true;
    }
    return false;
}

// ------------------------- Busquedas en vectores ---------------
int IndiceLibro(vector<Libro>& lista, int codigo) {
    int n = lista.size();
    for (int i = 0; i < n; i++) {
        if (lista[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

int IndiceCliente(vector<Cliente>& lista, int carnet) {
    int n = lista.size();
    for (int i = 0; i < n; i++) {
        if (lista[i].carnet == carnet) {
            return i;
        }
    }
    return -1;
}

string NombreDeCliente(vector<Cliente>& lista, int carnet) {
    int i = IndiceCliente(lista, carnet);
    if (i >= 0) {
        return lista[i].nombreCliente;
    }
    return "(no registrado)";
}

string TituloDeLibro(vector<Libro>& lista, int codigo) {
    int i = IndiceLibro(lista, codigo);
    if (i >= 0) {
        return lista[i].titulo;
    }
    return "(eliminado)";
}

#endif
