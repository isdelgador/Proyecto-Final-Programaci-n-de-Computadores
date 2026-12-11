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


// --- Section-- Historial de Operaciones
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

// Constante para el máximo de registros en la matriz estática del historial
const int MAX_HISTORIAL = 500;

// Prototipos de funciones del módulo Historial
void verHistorial();
int cargarAsignaturasDesdeArchivo(vector<string>& nombres, double matrizHistorial[][2]);
double sumarPonderadoHistorialRec(const double matrizHistorial[][2], int fila, int totalFilas);
int sumarCreditosHistorialRec(const double matrizHistorial[][2], int fila, int totalFilas);
void mostrarTodoElHistorial(const vector<string>& nombres, const double matrizHistorial[][2], int totalFilas);
void mostrarPapaGlobalCarrera(const double matrizHistorial[][2], int totalFilas);
void mostrarMejorYPeorNota(const vector<string>& nombres, const double matrizHistorial[][2], int totalFilas);
void filtrarPorEstado(const vector<string>& nombres, const double matrizHistorial[][2], int totalFilas, bool buscarAprobadas);

int main() {
    verHistorial();
    return 0;
}

// 1. Menú interactivo del módulo Historial
void verHistorial() {
    vector<string> nombres;
    // Matriz [fila][2]: columna 0 = nota, columna 1 = créditos
    double matrizHistorial[MAX_HISTORIAL][2];

    int opcion = 0;

    do {
        // Recargar los datos desde 'asignaturas.txt' cada vez que se muestra el menú
        int totalRegistros = cargarAsignaturasDesdeArchivo(nombres, matrizHistorial);

        cout << "\n=========================================" << endl;
        cout << "     MODULO: HISTORIAL DE OPERACIONES    " << endl;
        cout << "=========================================" << endl;
        cout << "1. Ver todas las asignaturas y P.A.P.A.s guardados" << endl;
        cout << "2. Calcular P.A.P.A. global acumulado (toda la carrera)" << endl;
        cout << "3. Ver nota mayor y nota menor registradas" << endl;
        cout << "4. Filtrar asignaturas APROBADAS (>= 3.0)" << endl;
        cout << "5. Filtrar asignaturas REPROBADAS (< 3.0)" << endl;
        cout << "6. Volver al menu principal" << endl;
        cout << "Digite una opcion (1-6): ";
        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            opcion = 0;
        }

        switch (opcion) {
            case 1:
                mostrarTodoElHistorial(nombres, matrizHistorial, totalRegistros);
                break;
            case 2:
                mostrarPapaGlobalCarrera(matrizHistorial, totalRegistros);
                break;
            case 3:
                mostrarMejorYPeorNota(nombres, matrizHistorial, totalRegistros);
                break;
            case 4:
                filtrarPorEstado(nombres, matrizHistorial, totalRegistros, true);
                break;
            case 5:
                filtrarPorEstado(nombres, matrizHistorial, totalRegistros, false);
                break;
            case 6:
                cout << "\nRegresando al menu principal..." << endl;
                break;
            default:
                cout << "\n[Error] Opcion invalida. Digite un numero entre 1 y 6." << endl;
                break;
        }
    } while (opcion != 6);
}

// 2. Lee 'asignaturas.txt' y llena el vector de nombres y la matriz de [nota, creditos]
int cargarAsignaturasDesdeArchivo(vector<string>& nombres, double matrizHistorial[][2]) {
    nombres.clear();
    int contador = 0;

    ifstream archivo("asignaturas.txt");
    if (!archivo.is_open()) {
        return 0; // El archivo aún no existe o no se pudo abrir
    }

    string nombre;
    double nota;
    int creditos;

    while (archivo >> nombre >> nota >> creditos && contador < MAX_HISTORIAL) {
        nombres.push_back(nombre);
        matrizHistorial[contador][0] = nota;
        matrizHistorial[contador][1] = (double)creditos;
        contador++;
    }

    archivo.close();
    return contador;
}

// 3. Función recursiva para sumar (nota * créditos) de todo el historial
double sumarPonderadoHistorialRec(const double matrizHistorial[][2], int fila, int totalFilas) {
    if (fila == totalFilas) {
        return 0.0;
    }
    return (matrizHistorial[fila][0] * matrizHistorial[fila][1]) +
           sumarPonderadoHistorialRec(matrizHistorial, fila + 1, totalFilas);
}

// 4. Función recursiva para sumar los créditos totales de todo el historial
int sumarCreditosHistorialRec(const double matrizHistorial[][2], int fila, int totalFilas) {
    if (fila == totalFilas) {
        return 0;
    }
    return (int)matrizHistorial[fila][1] +
           sumarCreditosHistorialRec(matrizHistorial, fila + 1, totalFilas);
}

// 5. Muestra todas las asignaturas de 'asignaturas.txt' y los P.A.P.A. de 'historial_papa.txt'
void mostrarTodoElHistorial(const vector<string>& nombres, const double matrizHistorial[][2], int totalFilas) {
    cout << "\n=========================================" << endl;
    cout << "    ASIGNATURAS ACUMULADAS EN ARCHIVO    " << endl;
    cout << "=========================================" << endl;

    if (totalFilas == 0) {
        cout << "No hay asignaturas registradas en el historial." << endl;
    } else {
        cout << "Asignatura\t\tNota\tCreditos" << endl;
        cout << "-----------------------------------------" << endl;

        for (int i = 0; i < totalFilas; i++) {
            cout << nombres[i] << "\t\t"
                 << matrizHistorial[i][0] << "\t"
                 << (int)matrizHistorial[i][1] << endl;
        }
    }

    cout << "\n--- Resumen de P.A.P.A.s Calculados en Sesiones ---" << endl;
    ifstream archivoPapa("historial_papa.txt");
    if (!archivoPapa.is_open()) {
        cout << "No hay calculos de P.A.P.A. guardados aun." << endl;
    } else {
        double papaGuardado;
        int num = 1;
        bool hayDatos = false;

        while (archivoPapa >> papaGuardado) {
            cout << "Registro #" << num << ": " << papaGuardado << endl;
            num++;
            hayDatos = true;
        }

        if (!hayDatos) {
            cout << "El archivo de P.A.P.A. esta vacio." << endl;
        }
        archivoPapa.close();
    }
    cout << "=========================================" << endl;
}

// 6. Calcula el P.A.P.A. global con TODAS las materias guardadas en 'asignaturas.txt'
void mostrarPapaGlobalCarrera(const double matrizHistorial[][2], int totalFilas) {
    if (totalFilas == 0) {
        cout << "\n[Aviso] No hay datos suficientes en el historial para calcular el P.A.P.A. global." << endl;
        return;
    }

    double sumaPonderada = sumarPonderadoHistorialRec(matrizHistorial, 0, totalFilas);
    int totalCreditos = sumarCreditosHistorialRec(matrizHistorial, 0, totalFilas);
    double papaGlobal = sumaPonderada / totalCreditos;

    cout << "\n=========================================" << endl;
    cout << "      P.A.P.A. GLOBAL DE LA CARRERA      " << endl;
    cout << "=========================================" << endl;
    cout << "Total asignaturas cursadas : " << totalFilas << endl;
    cout << "Total creditos acumulados  : " << totalCreditos << endl;
    cout << "P.A.P.A. Acumulado Global  : " << papaGlobal << endl;
    cout << "=========================================" << endl;
}

// 7. Halla la nota mayor y la nota menor entre todas las notas registradas
void mostrarMejorYPeorNota(const vector<string>& nombres, const double matrizHistorial[][2], int totalFilas) {
    if (totalFilas == 0) {
        cout << "\n[Aviso] No hay notas registradas en el historial." << endl;
        return;
    }

    double notaMayor = matrizHistorial[0][0];
    string materiaMayor = nombres[0];

    double notaMenor = matrizHistorial[0][0];
    string materiaMenor = nombres[0];

    for (int i = 1; i < totalFilas; i++) {
        if (matrizHistorial[i][0] > notaMayor) {
            notaMayor = matrizHistorial[i][0];
            materiaMayor = nombres[i];
        }
        if (matrizHistorial[i][0] < notaMenor) {
            notaMenor = matrizHistorial[i][0];
            materiaMenor = nombres[i];
        }
    }

    cout << "\n=========================================" << endl;
    cout << "      EXTREMOS ACADEMICOS REGISTRADOS    " << endl;
    cout << "=========================================" << endl;
    cout << "Nota Mayor : " << notaMayor << " (" << materiaMayor << ")" << endl;
    cout << "Nota Menor : " << notaMenor << " (" << materiaMenor << ")" << endl;
    cout << "=========================================" << endl;
}

// 8. Filtra y muestra asignaturas aprobadas (>= 3.0) o reprobadas (< 3.0)
void filtrarPorEstado(const vector<string>& nombres, const double matrizHistorial[][2], int totalFilas, bool buscarAprobadas) {
    if (totalFilas == 0) {
        cout << "\n[Aviso] No hay asignaturas registradas en el historial." << endl;
        return;
    }

    if (buscarAprobadas) {
        cout << "\n--- ASIGNATURAS APROBADAS (Nota >= 3.0) ---" << endl;
    } else {
        cout << "\n--- ASIGNATURAS REPROBADAS (Nota < 3.0) ---" << endl;
    }

    int encontradas = 0;

    for (int i = 0; i < totalFilas; i++) {
        bool esAprobada;
        if (matrizHistorial[i][0] >= 3.0) {
            esAprobada = true;
        } else {
            esAprobada = false;
        }

        if (esAprobada == buscarAprobadas) {
            cout << "- " << nombres[i]
                 << " | Nota: " << matrizHistorial[i][0]
                 << " | Creditos: " << (int)matrizHistorial[i][1] << endl;
            encontradas++;
        }
    }

    if (encontradas == 0) {
        cout << "No se encontraron asignaturas en esta categoria." << endl;
    }
}
