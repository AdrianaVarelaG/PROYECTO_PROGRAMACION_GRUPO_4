#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <Estructuras.h>

using namespace std;
vector <Libro> CargarLibros(string NombreArchivo);
void LibrosNoDisponible(string NombreArchivo);
void ClientesConMultas(string ArchivoPrestamos, string ArchivoClientes);
void LibrosMasPrestados(string NombreArchivo);
void LibrosOrdenadosPorAnio(string NombreArchivo);

vector <Libro> CargarLibros(string NombreArchivo)
{
    vector<Libro> libros;
    Libro libro;

    ifstream archivo(NombreArchivo, ios::binary);

    if(archivo.is_open())
    {
        while(archivo.read((char*)&libro, sizeof(Libro)))
        {
            libros.push_back(libro);
        }

        archivo.close();
    }

    return libros;
}
void LibrosNoDisponible(string NombreArchivo)
{
    Libro libro;
    bool encontrado = false;

    ifstream archivo(NombreArchivo, ios::binary);

    system("cls");

    cout << "\n==================================================" << endl;
    cout << "              LIBROS NO DISPONIBLES               " << endl;
    cout << "==================================================" << endl;

    if(archivo.is_open())
    {
        while(archivo.read((char*)&libro, sizeof(Libro)))
        {
            if(libro.disponibles == 0)
            {
                cout << "\nCodigo: " << libro.codigo << endl;
                cout << "Titulo: " << libro.titulo << endl;
                cout << "Autor: " << libro.autor << endl;
                cout << "Año de publicacion: " << libro.anioPublicacion << endl;
                cout << "Total de ejemplares: " << libro.totalEjemplares << endl;
                cout << "Disponibles: " << libro.disponibles << endl;
                cout << "------------------------------------------" << endl;

                encontrado = true;
            }
        }

        archivo.close();

        if(!encontrado)
        {
            cout << "\nNo existen libros sin ejemplares disponibles." << endl;
        }
    }
    else
    {
        cout << "\nNo es posible abrir el archivo: " << NombreArchivo << endl;
    }

    cout << endl;
    system("pause");
}
void ClientesConMultas(string ArchivoPrestamos, string ArchivoClientes)
{
    Prestamo prestamo;
    Cliente cliente;

    vector<int> carnets;
    vector<double> multas;

    ifstream archivoPrestamos(ArchivoPrestamos, ios::binary);

    system("cls");

    cout << "\n==================================================" << endl;
    cout << "                CLIENTES CON MULTAS               " << endl;
    cout << "==================================================" << endl;

    if(!archivoPrestamos.is_open())
    {
        cout << "\nNo es posible abrir el archivo: "
             << ArchivoPrestamos << endl;

        system("pause");
        return;
    }

    while(archivoPrestamos.read((char*)&prestamo, sizeof(Prestamo)))
    {
        if(prestamo.Multa > 0)
        {
            bool encontrado = false;

            for(int i = 0; i < carnets.size(); i++)
            {
                if(carnets[i] == prestamo.carnetCliente)
                {
                    multas[i] += prestamo.Multa;
                    encontrado = true;
                    break;
                }
            }

            if(!encontrado)
            {
                carnets.push_back(prestamo.carnetCliente);
                multas.push_back(prestamo.Multa);
            }
        }
    }

    archivoPrestamos.close();

    if(carnets.empty())
    {
        cout << "\nNo existen clientes con multas." << endl;
        system("pause");
        return;
    }

    ifstream archivoClientes(ArchivoClientes, ios::binary);

    if(!archivoClientes.is_open())
    {
        cout << "\nNo es posible abrir el archivo: "
             << ArchivoClientes << endl;

        system("pause");
        return;
    }

    for(int i = 0; i < carnets.size(); i++)
    {
        archivoClientes.clear();
        archivoClientes.seekg(0, ios::beg);

        bool encontrado = false;

        while(archivoClientes.read((char*)&cliente, sizeof(Cliente)))
        {
            if(cliente.carnet == carnets[i])
            {
                cout << "\nCarnet: " << cliente.carnet << endl;
                cout << "Nombre: " << cliente.nombreCliente << endl;
                cout << "Celular: " << cliente.celular << endl;

                cout << "Multa acumulada: Bs. "
                     << fixed << setprecision(2)
                     << multas[i] << endl;

                cout << "------------------------------------------" << endl;

                encontrado = true;
                break;
            }
        }

        if(!encontrado)
        {
            cout << "\nCliente con carnet " << carnets[i]
                 << " no encontrado." << endl;
        }
    }

    archivoClientes.close();

    system("pause");
}
void LibrosMasPrestados(string NombreArchivo)
{
    vector<Libro> libros = CargarLibros(NombreArchivo);

    system("cls");

    cout << "\n==================================================" << endl;
    cout << "                 LIBROS MAS PRESTADOS             " << endl;
    cout << "==================================================" << endl;

    if(libros.empty())
    {
        cout << "\nNo existen libros registrados o no se pudo abrir el archivo." << endl;
        system("pause");
        return;
    }

    // Ordenar de mayor a menor cantidad de prestamos
    sort(libros.begin(), libros.end(),
        [](Libro a, Libro b)
        {
            return a.vecesPrestado > b.vecesPrestado;
        });

    for(int i = 0; i < libros.size(); i++)
    {
        cout << "\nCodigo: " << libros[i].codigo << endl;
        cout << "Titulo: " << libros[i].titulo << endl;
        cout << "Autor: " << libros[i].autor << endl;
        cout << "Año: " << libros[i].anioPublicacion << endl;
        cout << "Veces prestado: " << libros[i].vecesPrestado << endl;

        cout << "------------------------------------------" << endl;
    }

    system("pause");
}
void LibrosOrdenadosPorAnio(string NombreArchivo)
{
    vector<Libro> libros = CargarLibros(NombreArchivo);

    system("cls");

    cout << "\n==================================================" << endl;
    cout << "              LIBROS ORDENADOS POR AÑO            " << endl;
    cout << "==================================================" << endl;

    if(libros.empty())
    {
        cout << "\nNo existen libros registrados o no se pudo abrir el archivo." << endl;
        system("pause");
        return;
    }

    // Ordenar de menor a mayor año de publicacion
    sort(libros.begin(), libros.end(),
        [](Libro a, Libro b)
        {
            return a.anioPublicacion < b.anioPublicacion;
        });

    for(int i = 0; i < libros.size(); i++)
    {
        cout << "\nCodigo: " << libros[i].codigo << endl;
        cout << "Titulo: " << libros[i].titulo << endl;
        cout << "Autor: " << libros[i].autor << endl;
        cout << "Año de publicacion: " << libros[i].anioPublicacion << endl;

        cout << "------------------------------------------" << endl;
    }

    system("pause");
}
