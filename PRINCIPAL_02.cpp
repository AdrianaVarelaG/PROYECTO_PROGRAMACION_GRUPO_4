#include <iostream>
#include <windows.h>
#include "Utilidades.h"
#include "Ilsen.h"
#include "Adriana.h"

using namespace std;

void MenuPrincipal();
void MENU1();
void MENU2();
void MENU3();
void MENU4();
void MENU5();

int main(){

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    MenuPrincipal();

    return 0;
}

void MenuPrincipal(){
    int opcion;
    do{
        system("cls");
        cout<<"\n=================================================="<<endl;
        cout<<"          BIBLIOTECA MUNICIPAL DE LA PAZ          "<<endl;
        cout<<"=================================================="<<endl;
        cout<<"1. GESTION DE LIBROS"<<endl;
        cout<<"2. GESTION DE CLIENTES"<<endl;
        cout<<"3. PRESTAMOS Y DEVOLUCIONES"<<endl;
        cout<<"4. BUSQUEDA DE LIBROS"<<endl;
        cout<<"5. REPORTES"<<endl;
        cout<<"0. SALIR"<<endl;
        cout<<"=================================================="<<endl;
        opcion = LeerEntero("Seleccione una opcion: ");

        switch(opcion){
            case 1: MENU1(); break;
            case 2: MENU2(); break;
            case 3: MENU3(); break;
            case 4: MENU4(); break;
            case 5: MENU5(); break;
            case 0: break;
            default:
                cout<<"Opcion no valida."<<endl;
                system("pause");
        }
    }while(opcion!=0);
    cout<<"SALIENDO DEL SISTEMA..."<<endl;
}

void MENU1(){
    int opcion1;
    do{
        system("cls");
        cout<<"\n=================================================="<<endl;
        cout<<"                 GESTION DE LIBROS                "<<endl;
        cout<<"=================================================="<<endl;
        cout<<"1. Registrar libro"<<endl;
        cout<<"2. Mostrar todos los libros"<<endl;
        cout<<"3. Modificar libro"<<endl;
        cout<<"4. Eliminar libro"<<endl;
        cout<<"5. Volver Menu Principal"<<endl;
        cout<<"=================================================="<<endl;
        opcion1 = LeerEntero("Seleccione una opcion: ");

        switch(opcion1){
            case 1: AdicionarLibros(ARCHIVO_LIBROS); break;
            case 2: ListadoLibros(ARCHIVO_LIBROS); break;
            case 3: ModificarLibros(ARCHIVO_LIBROS); break;
            case 4: EliminarLibros(ARCHIVO_LIBROS); break;
            case 5: break;
            default:
                cout<<"Opcion no valida."<<endl;
                system("pause");
        }
    } while(opcion1!=5);
}

void MENU2(){
    int opcion2;
    do{
        system("cls");
        cout<<"\n=================================================="<<endl;
        cout<<"                GESTION DE CLIENTES               "<<endl;
        cout<<"=================================================="<<endl;
        cout<<"1. Registrar cliente"<<endl;
        cout<<"2. Mostrar clientes"<<endl;
        cout<<"3. Buscar cliente"<<endl;
        cout<<"4. Volver Menu Principal"<<endl;
        cout<<"=================================================="<<endl;
        opcion2 = LeerEntero("Seleccione una opcion: ");

        switch(opcion2){
            case 1: RegistrarCliente(ARCHIVO_CLIENTES); break;
            case 2: ListaClientes(ARCHIVO_CLIENTES); break;
            case 3: BuscarClientePorCarnet(ARCHIVO_CLIENTES); break;
            case 4: break;
            default:
                cout<<"Opcion no valida."<<endl;
                system("pause");
        }
    } while(opcion2!=4);
}
void MENU3(){
    int opcion3;
    do{
        system("cls");
        cout<<"\n=================================================="<<endl;
        cout<<"             PRESTAMOS Y DEVOLUCIONES             "<<endl;
        cout<<"=================================================="<<endl;
        cout<<"1. Registrar prestamo"<<endl;
        cout<<"2. Registrar devolucion"<<endl;
        cout<<"3. Mostrar prestamos activos"<<endl;
        cout<<"4. Consultar multas"<<endl;
        cout<<"5. Registrar multa saldada"<<endl;
        cout<<"6. Volver Menu Principal"<<endl;
        cout<<"=================================================="<<endl;
        opcion3 = LeerEntero("Seleccione una opcion: ");

        switch(opcion3){
            case 1: RegistrarPrestamo(ARCHIVO_LIBROS, ARCHIVO_CLIENTES, ARCHIVO_PRESTAMOS); break;
            case 2: RegistrarDevolucion(ARCHIVO_LIBROS, ARCHIVO_PRESTAMOS); break;
            case 3: MostrarPrestamosActivos(ARCHIVO_LIBROS, ARCHIVO_CLIENTES, ARCHIVO_PRESTAMOS); break;
            case 4: ConsultarMultas(ARCHIVO_LIBROS, ARCHIVO_CLIENTES, ARCHIVO_PRESTAMOS); break;
            case 5: RegistrarMultaSaldada(ARCHIVO_LIBROS, ARCHIVO_CLIENTES, ARCHIVO_PRESTAMOS); break;
            case 6: break;
            default:
                cout<<"Opcion no valida."<<endl;
                system("pause");
        }
    } while(opcion3!=6);
}

void MENU4(){
    int opcion4;
    do{
        system("cls");
        cout<<"\n=================================================="<<endl;
        cout<<"                BUSQUEDA DE LIBROS                "<<endl;
        cout<<"=================================================="<<endl;
        cout<<"1. Buscar por titulo"<<endl;
        cout<<"2. Buscar por autor"<<endl;
        cout<<"3. Consultar disponibilidad"<<endl;
        cout<<"4. Volver Menu Principal"<<endl;
        cout<<"=================================================="<<endl;
        opcion4 = LeerEntero("Seleccione una opcion: ");

        switch(opcion4){
            case 1: BuscarLibros(ARCHIVO_LIBROS); break;
            case 2: BuscarPorAutor(ARCHIVO_LIBROS); break;
            case 3: ControlarDisponibilidad(ARCHIVO_LIBROS); break;
            case 4: break;
            default:
                cout<<"Opcion no valida."<<endl;
                system("pause");
        }
    } while(opcion4!=4);
}

void MENU5(){
    int opcion5;
    do{
        system("cls");
        cout<<"\n=================================================="<<endl;
        cout<<"                     REPORTES                     "<<endl;
        cout<<"=================================================="<<endl;
        cout<<"1. Libros no disponibles"<<endl;
        cout<<"2. Clientes con multas"<<endl;
        cout<<"3. Libros mas prestados"<<endl;
        cout<<"4. Libros ordenados por año"<<endl;
        cout<<"5. Volver Menu Principal"<<endl;
        cout<<"=================================================="<<endl;
        opcion5 = LeerEntero("Seleccione una opcion: ");

        switch(opcion5){
            case 1: LibrosNoDisponible(ARCHIVO_LIBROS, ARCHIVO_PRESTAMOS); break;
            case 2: ClientesConMultas(ARCHIVO_PRESTAMOS, ARCHIVO_CLIENTES); break;
            case 3: LibrosMasPrestados(ARCHIVO_LIBROS); break;
            case 4: LibrosOrdenadosPorAnio(ARCHIVO_LIBROS); break;
            case 5: break;
            default:
                cout<<"Opcion no valida."<<endl;
                system("pause");
        }
    } while(opcion5!=5);
}
