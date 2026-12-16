#include <iomanip>
#include "Utilidades.h"

// Reportes
void LibrosNoDisponible(string ArchivoLibros, string ArchivoPrestamos);
void ClientesConMultas(string ArchivoPrestamos, string ArchivoClientes);
void LibrosMasPrestados(string NombreArchivo);
void LibrosOrdenadosPorAnio(string NombreArchivo);
// Prestamos y devoluciones
void RegistrarPrestamo(string ArchivoLibros, string ArchivoClientes, string ArchivoPrestamos);
void RegistrarDevolucion(string ArchivoLibros, string ArchivoPrestamos);
void MostrarPrestamosActivos(string ArchivoLibros, string ArchivoClientes, string ArchivoPrestamos);
void ConsultarMultas(string ArchivoLibros, string ArchivoClientes, string ArchivoPrestamos);
void RegistrarMultaSaldada(string ArchivoLibros, string ArchivoClientes, string ArchivoPrestamos);

// REPORTES
void LibrosNoDisponible(string ArchivoLibros, string ArchivoPrestamos) {
    system ("cls");
    vector<Libro> libros = CargarLibros(ArchivoLibros);
    vector<Prestamo> prestamos = CargarPrestamos(ArchivoPrestamos);
    bool encontrado = false;
    int nLibros = libros.size();
    int nPrestamos = prestamos.size();

    cout << "\n==================================================" << endl;
    cout << "              LIBROS NO DISPONIBLES               " << endl;
    cout << "==================================================" << endl;

    for (int i = 0; i < nLibros; i++) {
        if (libros[i].disponibles == 0) {
            bool hayFecha = false;
            Fecha masCercana;
            masCercana.anio = 0;
            masCercana.mes = 0;
            masCercana.dia = 0;
            for (int k = 0; k < nPrestamos; k++) {
                if (prestamos[k].idLibro == libros[i].codigo && !prestamos[k].devuelto) {
                    if (!hayFecha || FechaADias(prestamos[k].fechaLimite) < FechaADias(masCercana)) {
                        masCercana = prestamos[k].fechaLimite;
                        hayFecha = true;
                    }
                }
            }

            cout << "\nCodigo: " << libros[i].codigo << endl;
            cout << "Titulo: " << libros[i].titulo << endl;
            cout << "Autor: " << libros[i].autor << endl;
            cout << "Año de publicacion: " << libros[i].anioPublicacion << endl;
            cout << "Total de ejemplares: " << libros[i].totalEjemplares << endl;
            cout << "Disponibles: " << libros[i].disponibles << endl;
            if (hayFecha) {
                cout << "Fecha de devolucion esperada: " << FechaTexto(masCercana) << endl;
            }
            cout << "------------------------------------------" << endl;
            encontrado = true;
        }
    }
    if (!encontrado) {
        cout << "\nNo existen libros sin ejemplares disponibles." << endl;
    }
    cout << endl;
    system ("pause");
}

void ClientesConMultas(string ArchivoPrestamos, string ArchivoClientes) {
    system ("cls");
    vector<Prestamo> prestamos = CargarPrestamos(ArchivoPrestamos);
    vector<Cliente> clientes = CargarClientes(ArchivoClientes);
    vector<int> carnets;
    vector<double> multas;
    int nPrestamos = prestamos.size();

    cout << "\n==================================================" << endl;
    cout << "                CLIENTES CON MULTAS               " << endl;
    cout << "==================================================" << endl;

    for (int k = 0; k < nPrestamos; k++) {
        double multa = MultaDePrestamo(prestamos[k]);
        if (multa > 0) {
            bool encontrado = false;
            int nCarnets = carnets.size();
            for (int i = 0; i < nCarnets; i++) {
                if (carnets[i] == prestamos[k].carnetCliente) {
                    multas[i] = multas[i] + multa;
                    encontrado = true;
                }
            }
            if (!encontrado) {
                carnets.push_back(prestamos[k].carnetCliente);
                multas.push_back(multa);
            }
        }
    }

    if (carnets.empty()) {
        cout << "\nNo existen clientes con multas." << endl;
    }
    else {
        int nCarnets = carnets.size();
        for (int i = 0; i < nCarnets; i++) {
            int pos = IndiceCliente(clientes, carnets[i]);
            if (pos >= 0) {
                cout << "\nCarnet: " << clientes[pos].carnet << endl;
                cout << "Nombre: " << clientes[pos].nombreCliente << endl;
                cout << "Celular: " << clientes[pos].celular << endl;
            }
            else {
                cout << "\nCarnet: " << carnets[i] << " (cliente no registrado)" << endl;
            }
            cout << "Multa acumulada: Bs. " << fixed << setprecision(2) << multas[i] << endl;
            cout << "------------------------------------------" << endl;
        }
    }
    system ("pause");
}

void LibrosMasPrestados(string NombreArchivo) {
    system ("cls");
    vector<Libro> lista = CargarLibros(NombreArchivo);
    int n = lista.size();

    cout << "\n==================================================" << endl;
    cout << "                 LIBROS MAS PRESTADOS             " << endl;
    cout << "==================================================" << endl;

    if (n == 0) {
        cout << "\nNo existen libros registrados o no se pudo abrir el archivo." << endl;
    }
    else {
        // Ordenamiento burbuja
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - 1 - i; j++) {
                if (lista[j].vecesPrestado < lista[j + 1].vecesPrestado) {
                    Libro temp = lista[j];
                    lista[j] = lista[j + 1];
                    lista[j + 1] = temp;
                }
            }
        }
        for (int i = 0; i < n; i++) {
            cout << "\nCodigo: " << lista[i].codigo << endl;
            cout << "Titulo: " << lista[i].titulo << endl;
            cout << "Autor: " << lista[i].autor << endl;
            cout << "Año: " << lista[i].anioPublicacion << endl;
            cout << "Veces prestado: " << lista[i].vecesPrestado << endl;
            cout << "------------------------------------------" << endl;
        }
    }
    system ("pause");
}

void LibrosOrdenadosPorAnio(string NombreArchivo) {
    system ("cls");
    vector<Libro> lista = CargarLibros(NombreArchivo);
    int n = lista.size();

    cout << "\n==================================================" << endl;
    cout << "              LIBROS ORDENADOS POR AÑO            " << endl;
    cout << "==================================================" << endl;

    if (n == 0) {
        cout << "\nNo existen libros registrados o no se pudo abrir el archivo." << endl;
    }
    else {
        // Ordenamiento burbuja
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - 1 - i; j++) {
                if (lista[j].anioPublicacion > lista[j + 1].anioPublicacion) {
                    Libro temp = lista[j];
                    lista[j] = lista[j + 1];
                    lista[j + 1] = temp;
                }
            }
        }
        for (int i = 0; i < n; i++) {
            cout << "\nCodigo: " << lista[i].codigo << endl;
            cout << "Titulo: " << lista[i].titulo << endl;
            cout << "Autor: " << lista[i].autor << endl;
            cout << "Año de publicacion: " << lista[i].anioPublicacion << endl;
            cout << "------------------------------------------" << endl;
        }
    }
    system ("pause");
}

// PRESTAMOS Y DEVOLUCIONES
void RegistrarPrestamo(string ArchivoLibros, string ArchivoClientes, string ArchivoPrestamos) {
    system ("cls");
    vector<Libro> libros = CargarLibros(ArchivoLibros);
    vector<Cliente> clientes = CargarClientes(ArchivoClientes);
    vector<Prestamo> prestamos = CargarPrestamos(ArchivoPrestamos);
    Prestamo nuevo;
    int carnet, codigo, posCliente, posLibro;
    int n = prestamos.size();

    cout << "\n\tREGISTRAR PRÉSTAMO" << endl;
    cout << "\t===================" << endl;
    cout << "Ingrese el carnet del cliente: ";
    cin >> carnet;
    cin.ignore();

    posCliente = IndiceCliente(clientes, carnet);
    if (posCliente < 0) {
        cout << "El cliente no está registrado" << endl;
        system ("pause");
        return;
    }
    cout << "Cliente: " << clientes[posCliente].nombreCliente << endl;
    for (int i = 0; i < n; i++) {
        if (prestamos[i].carnetCliente == carnet && !prestamos[i].devuelto && MultaDePrestamo(prestamos[i]) > 0) {
            cout << "El cliente tiene un préstamo vencido con multa. Debe devolverlo antes de pedir otro libro" << endl;
            system ("pause");
            return;
        }
    }

    cout << "Ingrese el código del libro: ";
    cin >> codigo;
    cin.ignore();

    posLibro = IndiceLibro(libros, codigo);
    if (posLibro < 0) {
        cout << "Libro no encontrado" << endl;
        system ("pause");
        return;
    }
    cout << "Libro: " << libros[posLibro].titulo << endl;
    if (libros[posLibro].disponibles < 1) {
        cout << "No hay ejemplares disponibles de este libro" << endl;
        system ("pause");
        return;
    }
    for (int i = 0; i < n; i++) {
        if (prestamos[i].carnetCliente == carnet && prestamos[i].idLibro == codigo && !prestamos[i].devuelto) {
            cout << "El cliente ya tiene prestado este libro" << endl;
            system ("pause");
            return;
        }
    }

    nuevo.carnetCliente = carnet;
    nuevo.idLibro = codigo;
    nuevo.fechaPrestamo = LeerFecha("Fecha de préstamo");
    nuevo.diasPrestamo = DIAS_PRESTAMO;
    nuevo.fechaLimite = SumarDias(nuevo.fechaPrestamo, DIAS_PRESTAMO);
    nuevo.fechaDevolucion.anio = 0;
    nuevo.fechaDevolucion.mes = 0;
    nuevo.fechaDevolucion.dia = 0;
    nuevo.Multa = 0;
    nuevo.devuelto = false;

    libros[posLibro].disponibles--;
    libros[posLibro].vecesPrestado++;

    if (ActualizarLibro(ArchivoLibros, posLibro, libros[posLibro]) && GuardarPrestamo(ArchivoPrestamos, nuevo)) {
        cout << "\nPréstamo registrado" << endl;
        cout << "Fecha límite de devolución: " << FechaTexto(nuevo.fechaLimite) << " (" << DIAS_PRESTAMO << " días)" << endl;
    }
    else {
        cout << "No es posible abrir el archivo" << endl;
    }
    system ("pause");
}

void RegistrarDevolucion(string ArchivoLibros, string ArchivoPrestamos) {
    system ("cls");
    vector<Libro> libros = CargarLibros(ArchivoLibros);
    vector<Prestamo> prestamos = CargarPrestamos(ArchivoPrestamos);
    bool encontrado = false;
    int carnet, codigo;
    int n = prestamos.size();

    cout << "\n\tREGISTRAR DEVOLUCIÓN" << endl;
    cout << "\t=====================" << endl;
    cout << "Ingrese el carnet del cliente: ";
    cin >> carnet;
    cin.ignore();
    cout << "Ingrese el código del libro: ";
    cin >> codigo;
    cin.ignore();

    for (int i = 0; i < n && !encontrado; i++) {
        if (prestamos[i].carnetCliente == carnet && prestamos[i].idLibro == codigo && !prestamos[i].devuelto) {
            encontrado = true;
            Fecha entrega = LeerFecha("Fecha de devolución");

            if (FechaADias(entrega) < FechaADias(prestamos[i].fechaPrestamo)) {
                cout << "La devolución no puede ser anterior al préstamo (" << FechaTexto(prestamos[i].fechaPrestamo) << ")" << endl;
            }
            else {
                prestamos[i].fechaDevolucion = entrega;
                prestamos[i].Multa = CalcularMulta(prestamos[i], entrega);
                prestamos[i].devuelto = true;

                int posLibro = IndiceLibro(libros, codigo);
                if (posLibro >= 0 && libros[posLibro].disponibles < libros[posLibro].totalEjemplares) {
                    libros[posLibro].disponibles++;
                    ActualizarLibro(ArchivoLibros, posLibro, libros[posLibro]);
                }
                ActualizarPrestamo(ArchivoPrestamos, i, prestamos[i]);   // solo este prestamo

                cout << "\nDevolución registrada" << endl;
                if (prestamos[i].Multa > 0) {
                    int retraso = FechaADias(entrega) - FechaADias(prestamos[i].fechaLimite);
                    cout << "Retraso de " << retraso << " día(s). Multa a pagar: Bs. "
                         << fixed << setprecision(2) << prestamos[i].Multa << endl;
                }
                else {
                    cout << "Devuelto a tiempo, sin multa" << endl;
                }
            }
        }
    }
    if (!encontrado) {
        cout << "No se encontró un préstamo activo con esos datos" << endl;
    }
    system ("pause");
}

void MostrarPrestamosActivos(string ArchivoLibros, string ArchivoClientes, string ArchivoPrestamos) {
    system ("cls");
    vector<Libro> libros = CargarLibros(ArchivoLibros);
    vector<Cliente> clientes = CargarClientes(ArchivoClientes);
    vector<Prestamo> prestamos = CargarPrestamos(ArchivoPrestamos);
    bool hay = false;
    int n = prestamos.size();

    cout << "\n\tPRÉSTAMOS ACTIVOS" << endl;
    cout << "----------------------------------------------------------------------------------------------------" << endl;
    for (int i = 0; i < n; i++) {
        if (!prestamos[i].devuelto) {
            if (!hay) {
                cout << left << setw(26) << "Cliente" << setw(30) << "Libro" << setw(13) << "Prestamo"
                     << setw(13) << "Limite" << "Estado" << endl;
                cout << "----------------------------------------------------------------------------------------------------" << endl;
                hay = true;
            }
            double multa = MultaDePrestamo(prestamos[i]);
            cout << left << setw(26) << NombreDeCliente(clientes, prestamos[i].carnetCliente)
                 << setw(30) << TituloDeLibro(libros, prestamos[i].idLibro)
                 << setw(13) << FechaTexto(prestamos[i].fechaPrestamo)
                 << setw(13) << FechaTexto(prestamos[i].fechaLimite);
            if (multa > 0) {
                cout << "VENCIDO (multa Bs. " << fixed << setprecision(2) << multa << ")" << endl;
            }
            else {
                cout << "En plazo" << endl;
            }
        }
    }
    if (!hay) {
        cout << "No hay préstamos activos" << endl;
    }
    cout << "----------------------------------------------------------------------------------------------------" << endl;
    system ("pause");
}

void ConsultarMultas(string ArchivoLibros, string ArchivoClientes, string ArchivoPrestamos) {
    system ("cls");
    vector<Libro> libros = CargarLibros(ArchivoLibros);
    vector<Cliente> clientes = CargarClientes(ArchivoClientes);
    vector<Prestamo> prestamos = CargarPrestamos(ArchivoPrestamos);
    bool hay = false;
    double total = 0;
    int carnet;
    int n = prestamos.size();

    cout << "\n\tCONSULTAR MULTAS" << endl;
    cout << "\t=================" << endl;
    cout << "Ingrese el carnet del cliente: ";
    cin >> carnet;
    cin.ignore();

    if (IndiceCliente(clientes, carnet) < 0) {
        cout << "El cliente no está registrado" << endl;
    }
    else {
        cout << "\nCliente: " << NombreDeCliente(clientes, carnet) << endl;
        for (int i = 0; i < n; i++) {
            double multa = MultaDePrestamo(prestamos[i]);
            if (prestamos[i].carnetCliente == carnet && multa > 0) {
                cout << "  - " << TituloDeLibro(libros, prestamos[i].idLibro)
                     << ": Bs. " << fixed << setprecision(2) << multa;
                if (prestamos[i].devuelto) {
                    cout << " (ya devuelto)" << endl;
                }
                else {
                    cout << " (aún sin devolver)" << endl;
                }
                total = total + multa;
                hay = true;
            }
        }
        if (!hay) {
            cout << "No tiene multas" << endl;
        }
        else {
            cout << "TOTAL A PAGAR: Bs. " << fixed << setprecision(2) << total << endl;
        }
    }
    system ("pause");
}
void RegistrarMultaSaldada(string ArchivoLibros, string ArchivoClientes, string ArchivoPrestamos) {
    system ("cls");
    vector<Libro> libros = CargarLibros(ArchivoLibros);
    vector<Cliente> clientes = CargarClientes(ArchivoClientes);
    vector<Prestamo> prestamos = CargarPrestamos(ArchivoPrestamos);
    vector<int> pendientes;      // posiciones de los prestamos devueltos con multa sin pagar
    int carnet, opcion;
    int vencidos = 0;
    int n = prestamos.size();

    cout << "\n\tREGISTRAR MULTA SALDADA" << endl;
    cout << "\t========================" << endl;
    cout << "Ingrese el carnet del cliente: ";
    cin >> carnet;
    cin.ignore();

    if (IndiceCliente(clientes, carnet) < 0) {
        cout << "El cliente no está registrado" << endl;
        system ("pause");
        return;
    }
    cout << "\nCliente: " << NombreDeCliente(clientes, carnet) << endl;

    for (int i = 0; i < n; i++) {
        if (prestamos[i].carnetCliente == carnet) {
            if (prestamos[i].devuelto && prestamos[i].Multa > 0) {
                pendientes.push_back(i);
            }
            else if (!prestamos[i].devuelto && MultaDePrestamo(prestamos[i]) > 0) {
                vencidos++;
            }
        }
    }

    if (pendientes.empty()) {
        cout << "No tiene multas pendientes de pago" << endl;
        if (vencidos > 0) {
            cout << "Tiene " << vencidos << " préstamo(s) vencido(s) sin devolver. "
                 << "Primero registre la devolución para fijar la multa" << endl;
        }
        system ("pause");
        return;
    }

    int cantidad = pendientes.size();
    cout << "\nMultas pendientes de pago:" << endl;
    for (int k = 0; k < cantidad; k++) {
        int i = pendientes[k];
        cout << "  " << k + 1 << ". " << TituloDeLibro(libros, prestamos[i].idLibro)
             << " - Bs. " << fixed << setprecision(2) << prestamos[i].Multa
             << " (devuelto el " << FechaTexto(prestamos[i].fechaDevolucion) << ")" << endl;
    }
    cout << "\nIngrese el número de la multa que se pagó (0 = cancelar): ";
    cin >> opcion;
    cin.ignore();

    if (opcion == 0) {
        cout << "Operación cancelada" << endl;
    }
    else if (opcion < 1 || opcion > cantidad) {
        cout << "Número no válido, no se registró ningún pago" << endl;
    }
    else {
        int pos = pendientes[opcion - 1];
        double monto = prestamos[pos].Multa;
        prestamos[pos].Multa = 0;

        if (ActualizarPrestamo(ArchivoPrestamos, pos, prestamos[pos])) {
            cout << "\nMulta saldada" << endl;
            cout << "Pago registrado: Bs. " << fixed << setprecision(2) << monto
                 << " (" << FechaTexto(FechaHoy()) << ")" << endl;
        }
        else {
            cout << "No es posible abrir el archivo" << endl;
        }
    }
    system ("pause");
}
