#include <iostream>
#include <windows.h>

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
    system("cls");
    int opcion;
    do{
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
    cout<<"Seleccione una opcion:";
    cin >> opcion;

    switch(opcion){
        case 1:
        MENU1();
        break;

        case 2:
        MENU2();
        break;

        case 3:
        MENU3();
        break;

        case 4:
        MENU4();
        break;

        case 5:
        MENU5();
        break;

        default:
        if(opcion!=0){
            cout<<"Opcion no valida, ingrese nuevamente:";
            cin >>opcion;
        }
    }
    }while(opcion!=0);
    cout<<"SALIENDO DEL SISTEMA...";
}
void MENU1(){
    system("cls");
    int opcion1;
    do{
    cout<<"\n=================================================="<<endl;
    cout<<"                 GESTION DE LIBROS                "<<endl;
    cout<<"=================================================="<<endl;
    cout<<"1. Registrar libro"<<endl;
    cout<<"2. Mostrar todos los libros"<<endl;
    cout<<"3. Modificar libro"<<endl;
    cout<<"4. Eliminar libro"<<endl;
    cout<<"5. Volver Menu Principal"<<endl;
    cout<<"=================================================="<<endl;
    cout<<"Seleccione una opcion:";
    cin >> opcion1;

    switch(opcion1){
        case 1:
        cout<<"Eligio opcion 1";
        break;

        case 2:
        cout<<"Eligio opcion 2";
        break;

        case 3:
        cout<<"Eligio opcion 3";
        break;

        case 4:
        cout<<"Eligio opcion 4";
        break;

        default:
        if(opcion1!=5){
            cout<<"Opcion no valida, ingrese nuevamente:";
            cin >>opcion1;
            }
        }
    } while(opcion1!=5);
    MenuPrincipal();
}
void MENU2(){
    system("cls");
    int opcion2;
    do{
    cout<<"\n=================================================="<<endl;
    cout<<"                GESTION DE CLIENTES               "<<endl;
    cout<<"=================================================="<<endl;
    cout<<"1. Registrar cliente"<<endl;
    cout<<"2. Mostrar clientes"<<endl;
    cout<<"3. Buscar cliente"<<endl;
    cout<<"4. Volver Menu Principal"<<endl;
    cout<<"=================================================="<<endl;
    cout<<"Seleccione una opcion:";
    cin >> opcion2;

    switch(opcion2){
        case 1:
        cout<<"Eligio opcion 1";
        break;

        case 2:
        cout<<"Eligio opcion 2";
        break;

        case 3:
        cout<<"Eligio opcion 3";
        break;

        default:
        if(opcion2!=4){
            cout<<"Opcion no valida, ingrese nuevamente:";
            cin >>opcion2;
            }
        }
    } while(opcion2!=4);
    MenuPrincipal();
}
void MENU3(){
    system("cls");
    int opcion3;
    do{
    cout<<"\n=================================================="<<endl;
    cout<<"             PRESTAMOS Y DEVOLUCIONES             "<<endl;
    cout<<"=================================================="<<endl;
    cout<<"1. Registrar prestamo"<<endl;
    cout<<"2. Registrar devolucion"<<endl;
    cout<<"3. Mostrar prestamos activos"<<endl;
    cout<<"4. Consultar multas"<<endl;
    cout<<"5. Volver Menu Principal"<<endl;
    cout<<"=================================================="<<endl;
    cout<<"Seleccione una opcion:";
    cin >> opcion3;

    switch(opcion3){
        case 1:
        cout<<"Eligio opcion 1";
        break;

        case 2:
        cout<<"Eligio opcion 2";
        break;

        case 3:
        cout<<"Eligio opcion 3";
        break;

        case 4:
        cout<<"Eligio opcion 4";
        break;

        default:
        if(opcion3!=5){
            cout<<"Opcion no valida, ingrese nuevamente:";
            cin >>opcion3;
            }
        }
    }while(opcion3!=5);
    MenuPrincipal();
}
void MENU4(){
    system("cls");
    int opcion4;
    do{
    cout<<"\n=================================================="<<endl;
    cout<<"                BUSQUEDA DE LIBROS                "<<endl;
    cout<<"=================================================="<<endl;
    cout<<"1. Buscar por titulo"<<endl;
    cout<<"2. Buscar por autor"<<endl;
    cout<<"3. Consultar disponibilidad"<<endl;
    cout<<"4. Volver Menu Principal"<<endl;
    cout<<"=================================================="<<endl;
    cout<<"Seleccione una opcion:";
    cin >> opcion4;

    switch(opcion4){
        case 1:
        cout<<"Eligio opcion 1";
        break;

        case 2:
        cout<<"Eligio opcion 2";
        break;

        case 3:
        cout<<"Eligio opcion 3";
        break;

        default:
        if(opcion4!=4){
            cout<<"Opcion no valida, ingrese nuevamente:";
            cin >>opcion4;
            }
        }
    } while(opcion4!=4);
    MenuPrincipal();
}
void MENU5(){
    system("cls");
    int opcion5;
    do{
    cout<<"\n=================================================="<<endl;
    cout<<"                     REPORTES                     "<<endl;
    cout<<"=================================================="<<endl;
    cout<<"1. Libros no disponibles"<<endl;
    cout<<"2. Clientes con multas"<<endl;
    cout<<"3. Libros mas prestados"<<endl;
    cout<<"4. Libros ordenados por año"<<endl;
    cout<<"5. Volver Menu Principal"<<endl;
    cout<<"=================================================="<<endl;
    cout<<"Seleccione una opcion:";
    cin >> opcion5;

    switch(opcion5){
        case 1:
        cout<<"Eligio opcion 1";
        break;

        case 2:
        cout<<"Eligio opcion 2";
        break;

        case 3:
        cout<<"Eligio opcion 3";
        break;

        case 4:
        cout<<"Eligio opcion 4";
        break;

        default:
        if(opcion5!=5){
            cout<<"Opcion no valida, ingrese nuevamente:";
            cin >>opcion5;
            }
        }
    } while(opcion5!=5);
    MenuPrincipal();
}