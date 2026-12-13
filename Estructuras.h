#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

struct Fecha {
    int anio;
    int mes;
    int dia;
};

struct Libro {
    int codigo;
    char titulo[50];
    char autor[50];
    int anioPublicacion;
    int totalEjemplares;
    int disponibles;
    int vecesPrestado;
};

struct Cliente {
    int carnet;
    char nombreCliente[50];
    int celular;
};

struct Prestamo {
    int carnetCliente;
    int idLibro;
    Fecha fechaPrestamo;
    Fecha fechaLimite;
    Fecha fechaDevolucion;
    int diasPrestamo;
    double Multa;
    bool devuelto;
};

#endif
