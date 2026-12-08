/*Reminder:
1. Originalidad, integridad y modularidad del código fuente.
2. Legibilidad y documentación del código fuente (comentarios).
3. Creatividad.
4. Uso correcto de condicionales, ciclos, estructuras de datos, lectura y escritura
de archivos y funciones.
5.El programa debe funcionar por consola.
6. Implementación de un menú interactivo.
7.Uso de arreglos, vectores y/o matrices.
8.Se permite el uso de librerías externas.
9.Uso de funciones: Mínimo 5 funciones propias, al menos una debe ser
función recursiva.*/



//---Section (Isaac)---Interactive Menu---withSWITCH

#include <iostream>
#include <string>

using namespace std;

// Prototipos de funciones (las mias y las de Santiago para integrar después)
void mostrarMenuPrincipal();
void registrarUsuario();       // Santiago
void iniciarSesion();          // Santiago
void sesionActual();           // Isaac
void verHistorial();           // Santiago
void calculoRapido();          // Isaac
void borrarDatos();            // Santiago y Isaac

int main() {
    int opcionMenu = 0;

    // Arreglo estático con las opciones del menú principal
    string opcionesMenu[6] = {
        "1. Registro",
        "2. Inicio de sesion (Sesion Actual)",
        "3. Historial",
        "4. Calculo rapido",
        "5. Borrar data",
        "6. Salir"
    };

    do {
        cout << "\n=========================================" << endl;
        cout << "     BIENVENIDO AL PROGRAMA P.A.P.A      " << endl;
        cout << "=========================================" << endl;

        // Recorrido del arreglo de opciones
        for (int i = 0; i < 6; i++) {
            cout << opcionesMenu[i] << endl;
        }

        cout << "Digite la opcion (1-6): ";
        cin >> opcionMenu;

        // Validación básica si el usuario ingresa letras en vez de números
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            opcionMenu = 0;
        }

        switch (opcionMenu) {
            case 1:
                registrarUsuario();
                break;
            case 2:
                iniciarSesion();
                break;
            case 3:
                verHistorial();
                break;
            case 4:
                calculoRapido();
                break;
            case 5:
                borrarDatos();
                break;
            case 6:
                cout << "\nGracias por usar el programa P.A.P.A. Hasta pronto" << endl;
                break;
            default:
                cout << "\n[Error] Opcion invalida. Por favor digite un numero entre 1 y 6." << endl;
                break;
        }

    } while (opcionMenu != 6);

    return 0;
}


    return 0;
}
