#include <iostream>
#include <windows.h>
#include <string>
#include <fstream>
#include <vector>
#include <iomanip>
#include "Estructuras.h"
using namespace std;

// Clientes
bool ExisteCliente(string NombreArchivo, int carnetBuscado);
void RegistrarCliente(string NombreArchivo);
void ListaClientes(string NombreArchivo);
void BuscarClientePorCarnet(string NombreArchivo);
// Libros
void AdicionarLibros(string NombreArchivo);
void ListadoLibros(string NombreArchivo);
void BuscarLibros(string NombreArchivo);
void BuscarPorAutor(string NombreArchivo);
void ModificarLibros(string NombreArchivo);
void EliminarLibros(string NombreArchivo);
void ControlarDisponibilidad(string NombreArchivo);
void OrdenarPorAnio(string NombreArchivo);
void MasPrestados(string NombreArchivo);

//LIBROS
void AdicionarLibros(string NombreArchivo) {
    Libro Nombrelib;
    system("cls");
    cout << "\n\tREGISTRO DE UN LIBRO NUEVO" << endl;
    cout << "\t============================" << endl;
    cout << "Ingrese el título del libro: ";
    cin.getline(Nombrelib.titulo, 51);
    cout << "Ingrese el nombre del autor/a: ";
    cin.getline(Nombrelib.autor, 51);
    cout << "Ingrese el año de publicación (AAAA): ";
    cin >> Nombrelib.anioPublicacion;
    cout << "Ingrese el código del libro: ";
    cin >> Nombrelib.codigo;
    cin.ignore();
    cout << "Ingrese el total de ejemplares: ";
    cin >> Nombrelib.totalEjemplares;
    cin.ignore();

    if (Nombrelib.totalEjemplares <= 0) {
        Nombrelib.totalEjemplares = 0;
    }
    Nombrelib.disponibles = Nombrelib.totalEjemplares;
    Nombrelib.vecesPrestado = 0;

    ofstream archivo;
    archivo.open(NombreArchivo, ios::binary | ios::app);
    if (archivo.good()) {
        archivo.write((char*) &Nombrelib, sizeof(Libro));
        archivo.close();
        cout << "Se ha registrado el libro" << endl;
    } 
    else {
        cout << "No es posible abrir el archivo" << endl;
    }
    system ("pause");
}

void ListadoLibros(string NombreArchivo) {
    system("cls");
    Libro NombreLib;
    ifstream archivo;
    archivo.open(NombreArchivo, ios::binary);

    if (archivo.good()) {
        cout << "\n\tLISTADO DE LIBROS" << endl;
        cout << "----------------------------------------------------------------------------------------------------" << endl;
        cout << left << setw(11) << "Codigo" << setw(26) << "Titulo" << setw(22) << "Autor/a" << setw(22) << "Año de publicación" << setw(15) << "Disponibles" << setw(12) << "Prestamos" << endl;
        cout << "----------------------------------------------------------------------------------------------------" << endl;

        while (archivo.read((char*) &NombreLib, sizeof(Libro))) {
            cout <<right << setw(3) << setfill('0') << NombreLib.codigo << left << setfill(' ') << setw(8) << " " << setw(26) << NombreLib.titulo << setw(22) << NombreLib.autor << setw(22) << NombreLib.anioPublicacion << NombreLib.disponibles << "/" << setw(13) << NombreLib.totalEjemplares << setw(12) << NombreLib.vecesPrestado << endl;
        }
        cout << "----------------------------------------------------------------------------------------------------" << endl;
        archivo.close();
    } 
    else {
        cout << "No es posible abrir el archivo" << endl;
    }
    system ("pause");
}

void BuscarLibros(string NombreArchivo) {
    system ("cls");
    Libro NombreLib;
    bool encontrado = false;
    string Buscado;
    ifstream archivo;
    archivo.open(NombreArchivo, ios::binary);
    
    if (archivo.good()) {
        cout << "\n\tBUSCADOR DE LIBROS" << endl;
        cout << "Ingrese el título del libro que busca: ";
        getline(cin, Buscado);

        while (archivo.read((char*) &NombreLib, sizeof(Libro))) {
            string LibrosBus = NombreLib.titulo;
            if (LibrosBus.find(Buscado)!= string::npos) {
                cout << "\nLibro encontrado: " << NombreLib.titulo << endl;
                cout << "----------------------------------------" << endl;
                cout << "\tAutor: " << NombreLib.autor << endl;
                cout << "\tPublicacion: " << NombreLib.anioPublicacion << endl;
                cout << "\tCodigo: " << NombreLib.codigo << endl;
                cout << "\tDisponibles: " << NombreLib.disponibles << endl;
                cout << "----------------------------------------" << endl;
                encontrado = true;
            }
        }
        if (!encontrado) {
            cout << "Libro no encontrado." << endl;
        }
        archivo.close();
    } 
    else {
        cout << "No es posible abrir el archivo" << endl;
    }
    system ("pause");
}

void BuscarPorAutor(string NombreArchivo) {
    system ("cls");
    Libro NombreLib;
    bool encontrado = false;
    string Buscado;
    ifstream archivo;
    archivo.open(NombreArchivo, ios::binary);

    if (archivo.good()) {
        cout << "\n\tBUSCADOR DE LIBROS" << endl;
        cout << "Ingrese el autor del libro que busca: ";
        getline(cin, Buscado);

        while (archivo.read((char*) &NombreLib, sizeof(Libro))) {
            string AutorBusc = NombreLib.autor;
            if (AutorBusc.find(Buscado)!= string::npos) {
                cout << "\nAutor encontrado: " << NombreLib.autor << endl;
                cout << "----------------------------------------" << endl;
                cout << "\tLibro: " << NombreLib.titulo << endl;
                cout << "\tPublicación: " << NombreLib.anioPublicacion << endl;
                cout << "\tCódigo: " << NombreLib.codigo << endl;
                cout << "\tDisponibles: " << NombreLib.disponibles << endl;
                cout << "----------------------------------------" << endl;
                encontrado = true;
            }
        }
        if (!encontrado) {
            cout << "Autor no encontrado." << endl;
        }
        archivo.close();
    } 
    else {
        cout << "No es posible abrir el archivo" << endl;
    }
    system ("pause");
}

void ModificarLibros(string NombreArchivo) {
    system ("cls");
    Libro Nombrelib;
    bool encontrado = false;
    string Buscado;
    fstream archivo;
    archivo.open(NombreArchivo, ios::in | ios::out | ios::binary);

    if (archivo.good()) {
         cout << "\n\tMODIFICAR DATOS DEL LIBRO" << endl;
        cout << "Ingrese el codigo del libro a modificar: ";
        cin >> codBuscado;
        cin.ignore();

        while (archivo.read((char*) &Nombrelib, sizeof(Libro))) {
            if (Nombrelib.codigo == codBuscado) {
                cout << "\nLibro encontrado: " << Nombrelib.titulo << endl;
                cout << "Ingrese el nombre del libro: ";
                cin.getline(Nombrelib.titulo, 50);
                cout << "Ingrese el autor: ";
                cin.getline(Nombrelib.autor, 50);
                cout << "Ingrese el año de publicación (AAAA): ";
                cin >> Nombrelib.anioPublicacion;
                cout << "Ingrese el codigo: ";
                cin >> Nombrelib.codigo;
                cout << "Ingrese total de ejemplares: ";
                cin >> Nombrelib.totalEjemplares;

                archivo.seekp(-(int)sizeof(Libro), ios::cur);
                archivo.write((char*) &Nombrelib, sizeof(Libro));
                encontrado = true;
                cout << "Libro modificado correctamente" << endl;
            }
        }
        if (!encontrado) {
            cout << "Libro no encontrado" << endl;
        }
        archivo.close();
    } 
    else {
        cout << "No es posible abrir el archivo" << endl;
    }
    system ("pause");
}

void EliminarLibros(string NombreArchivo) {
    system ("cls");
    Libro lib;
    bool eliminado = false;
    int codEliminar;
    cout << "\n\tELIMINAR UN LIBRO" << endl;
    cout << "Ingrese el código del libro a eliminar: ";
    cin >> codEliminar;
    cin.ignore();

    ifstream archivoEntrada(NombreArchivo, ios::binary);
    ofstream archivoTemp("temp.bin", ios::binary);

    if (archivoEntrada.good() && archivoTemp.good()) {
        while (archivoEntrada.read((char*) &lib, sizeof(Libro))) {
            if (lib.codigo == codEliminar) {
                eliminado = true;
            } 
            else {
                archivoTemp.write((char*) &lib, sizeof(Libro));
            }
        }
    }
    if (archivoEntrada.is_open()) {
        archivoEntrada.close();
    }
    if (archivoTemp.is_open()) {
        archivoTemp.close();
    }
    remove(NombreArchivo.c_str());
    rename("temp.bin", NombreArchivo.c_str());

    if (eliminado) {
        cout << "Libro eliminado correctamente" << endl;
    } 
    else {
        cout << "No se encontro un libro con ese código." << endl;
    }
    system ("pause");
}

void ControlarDisponibilidad(string NombreArchivo) {
    system ("cls");
    Libro lib;
    bool encontrado = false;
    int codBuscado;
    cout << "\n\tDISPONIBILIDAD DE LOS LIBROS" << endl;
    cout << "Ingrese el código del libro: ";
    cin >> codBuscado;
    cin.ignore();

    ifstream archivo;
    archivo.open(NombreArchivo, ios::binary);

    if (archivo.good()) {
        while (archivo.read((char*) &lib, sizeof(Libro))) {
            if (lib.codigo == codBuscado) {
                encontrado = true;
                cout << "Título: " << lib.titulo << " | Disponibles: " << lib.disponibles << " de " << lib.totalEjemplares;
                if (lib.disponibles > 0) {
                    cout << " | DISPONIBLE" << endl;
                } 
                else {
                    cout << " | NO DISPONIBLE" << endl;
                }
            }
            if (!encontrado) {
                cout << "No se encontro el libro" << endl;
            }
        }
        archivo.close();
    } 
    else {
        cout << "No es posible abrir el archivo" << endl;
    }
    system ("pause");
}

void OrdenarPorAnio(string NombreArchivo) {
    system ("cls");
    vector<Libro> lista;
    Libro aux;
    ifstream archivo;
    archivo.open(NombreArchivo, ios::binary);

    if (archivo.good()) {
        while (archivo.read((char*) &aux, sizeof(Libro))) {
            lista.push_back(aux);
        }
        archivo.close();
    } 
    else {
        cout << "No es posible abrir el archivo" << endl;
    }

    int n = lista.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (lista[j].anioPublicacion > lista[j + 1].anioPublicacion) {
                Libro temp = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = temp;
            }
        }
    }
    cout << "\n\tLIBROS ORDENADOS POR AÑO" << endl;
    cout << "----------------------------------------------------------------------------------------------------" << endl;
    cout << left << setw(22) << "Año de Publicación" << " | " << setw(28) << "Título" << " | " << setw(24) << "Autor/a" << " | " << setw(8)  << "Código" << endl;
    cout << "----------------------------------------------------------------------------------------------------" << endl;
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            cout << left << setw(22) << lista[i].anioPublicacion << setw(28) << lista[i].titulo << setw(24) << lista[i].autor << right << setfill('0') << setw(3) << lista[i].codigo << setfill(' ') << left << endl;
        }
    }
    system("pause");
}

void MasPrestados(string NombreArchivo) {
    system("cls");
    vector<Libro> lista;
    Libro aux;
    ifstream archivo;
    archivo.open(NombreArchivo, ios::binary);

    if (archivo.good()) {
        while (archivo.read((char*) &aux, sizeof(Libro))) {
            lista.push_back(aux);
        }
        archivo.close();
    } 
    else {
        cout << "No es posible abrir el archivo" << endl;
    }

    int n = lista.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (lista[j].vecesPrestado < lista[j + 1].vecesPrestado) {
                Libro temp = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = temp;
            }
        }
    }
    cout << "\n\tCANTIDAD DE VECES PRESTADOS" << endl;
    cout << "--------------------------------------------------------------------------------" << endl;
    cout << " Nº  " << " | Título " << " | Autor/a " << " | Veces prestado" << endl;
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            cout << i + 1 << ". " << lista[i].titulo << " |" << lista[i].autor << " |" << lista[i].vecesPrestado << endl;
        }
    } 
    system("pause");
}

// CLIENTES
bool ExisteCliente(string NombreArchivo, int carnetBuscado) {
    Cliente EnCliente;
    bool encontrado = false;
    ifstream archivo;
    archivo.open(NombreArchivo, ios::binary);
    
    if (archivo.good()) {
        while (archivo.read((char*) &EnCliente, sizeof(Cliente))) {
            if (EnCliente.carnet == carnetBuscado) {
                encontrado = true;
            }
        }
        archivo.close();
    }
    return encontrado;
}

void RegistrarCliente(string NombreArchivo) {
    system ("cls");
    Cliente nuevoCli;
    cout << "\n\tREGISTRO DE CLIENTE" << endl;
    cout << "Ingrese los siguientes datos del cliente" << endl;
    cout << "- Carnet (C.I): ";
    cin >> nuevoCli.carnet;
    cin.ignore();

    if (ExisteCliente(NombreArchivo, nuevoCli.carnet)) {
        cout << "Ya existe un cliente registrado con ese carnet" << endl;
    } 
    else {
        cout << "- Nombre: ";
        cin.getline(nuevoCli.nombreCliente, 50);
        cout << "- Celular: ";
        cin >> nuevoCli.celular;
        cin.ignore();

        ofstream archivo;
        archivo.open(NombreArchivo, ios::binary | ios::app);
        if (archivo.good()) {
            archivo.write((char*) &nuevoCli, sizeof(Cliente));
            archivo.close();
            cout << "Cliente registrado correctamente" << endl;
        } 
        else {
            cout << "No es posible abrir el archivo" << endl;
        }
    }
    system ("pause");
}

void ListaClientes(string NombreArchivo) {
    system ("cls");
    Cliente cli;
    ifstream archivo;
    archivo.open(NombreArchivo, ios::binary);

    if (archivo.good()) {
        cout << "\n\tLISTADO DE CLIENTES" << endl;
        cout << "----------------------------------------------------------------------" << endl;
        cout << left << setw(30) << "Nombre" << " | " << setw(14) << "Carnet" << " | " << setw(14) << "Celular" << endl;
        cout << "----------------------------------------------------------------------" << endl;

        while (archivo.read((char*) &cli, sizeof(Cliente))) {
            cout << left << setw(30) << cli.nombreCliente << " | " << setw(14) << cli.carnet << " | " << setw(14) << cli.celular << endl;
        }
        cout << "----------------------------------------------------------------------" << endl;
        archivo.close();
    } 
    else {
        cout << "No es posible abrir el archivo" << endl;
    }
    system ("pause");
}

void BuscarClientePorCarnet(string NombreArchivo) {
    system ("cls");
    Cliente cli;
    bool encontrado = false;
    int carnetBuscado;
    ifstream archivo;
    archivo.open(NombreArchivo, ios::binary);

    if (archivo.good()) {
        cout << "\n\tBUSCAR CLIENTE" << endl;
        cout << "Ingrese el carnet del cliente: ";
        cin >> carnetBuscado;
        cin.ignore();

        while (archivo.read((char*) &cli, sizeof(Cliente))) {
            if (cli.carnet == carnetBuscado) {
                cout << "\nCliente encontrado" << endl; 
                cout << "\tNombre: " << cli.nombreCliente << endl;
                cout << "\tCarnet: " << cli.carnet << endl;
                cout << "\tCelular: " << cli.celular << endl;
                encontrado = true;
            }
        }
        if (!encontrado) {
            cout << "No se encontro un cliente con ese carnet" << endl;
        }
        archivo.close();
    } 
    else {
        cout << "No es posible abrir el archivo" << endl;
    }
    system ("pause");
}
