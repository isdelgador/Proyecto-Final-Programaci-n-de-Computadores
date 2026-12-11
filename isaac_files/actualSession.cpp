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


// --- Section (Isaac) --- Actual Session
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

// Constante para el máximo de filas de la matriz estática de la sesión
const int MAX_MATERIAS = 100;

// Prototipos de funciones modulares
void sesionActual();
void agregarAsignatura(vector<string>& nombres, vector<double>& notas, vector<int>& creditos, double matrizDatos[][2], int& totalFilas);
double sumarPonderadoRec(const double matrizDatos[][2], int filaActual, int totalFilas);
int sumarCreditosRec(const double matrizDatos[][2], int filaActual, int totalFilas);
void calcularYGuardarPapaSesion(const double matrizDatos[][2], int totalFilas, vector<double>& historialPapaSesion);
void mostrarResumenSesion(const vector<string>& nombres, const double matrizDatos[][2], int totalFilas, const vector<double>& historialPapaSesion);

int main() {
    sesionActual();
    return 0;
}

// 1. Función principal de la Sesión Actual con submenú interactivo
void sesionActual() {
    // Vectores x para la sesión
    vector<string> nombresAsignaturas;
    vector<double> notasAsignaturas;
    vector<int> creditosAsignaturas;
    vector<double> historialPapaSesion;

    // Matriz bidimensional [fila][2]: columna 0 = nota definitiva, columna 1 = créditos
    double matrizSesion[MAX_MATERIAS][2];
    int totalMateriasSesion = 0;

    int opcion = 0;

    do {
        cout << "\n=========================================" << endl;
        cout << "        MODULO: SESION ACTUAL            " << endl;
        cout << "=========================================" << endl;
        cout << "1. Agregar asignatura (nota, nombre, creditos)" << endl;
        cout << "2. Calcular P.A.P.A. de la sesion actual" << endl;
        cout << "3. Ver resumen de la sesion actual" << endl;
        cout << "4. Volver al menu principal" << endl;
        cout << "Digite una opcion (1-4): ";
        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            opcion = 0;
        }

        switch (opcion) {
            case 1:
                agregarAsignatura(nombresAsignaturas, notasAsignaturas, creditosAsignaturas, matrizSesion, totalMateriasSesion);
                break;
            case 2:
                calcularYGuardarPapaSesion(matrizSesion, totalMateriasSesion, historialPapaSesion);
                break;
            case 3:
                mostrarResumenSesion(nombresAsignaturas, matrizSesion, totalMateriasSesion, historialPapaSesion);
                break;
            case 4:
                cout << "\nRegresando al menu principal..." << endl;
                break;
            default:
                cout << "\n[Error] Opcion invalida. Digite un numero entre 1 y 4." << endl;
                break;
        }
    } while (opcion != 4);
}

// 2. Agrega una asignatura a los vectores, a la matriz y la guarda en 'asignaturas.txt'
void agregarAsignatura(vector<string>& nombres, vector<double>& notas, vector<int>& creditos, double matrizDatos[][2], int& totalFilas) {
    if (totalFilas >= MAX_MATERIAS) {
        cout << "\n[Aviso] Limite maximo de 100 materias por sesion alcanzado." << endl;
        return;
    }

    string nombre;
    double nota;
    int cred;

    cout << "\n--- Registrar Nueva Asignatura ---" << endl;
    cout << "Nombre de la asignatura (sin espacios, ej. Programacion): ";
    cin >> nombre;

    cout << "Nota definitiva (0.0 - 5.0): ";
    cin >> nota;
    while (cin.fail() || nota < 0.0 || nota > 5.0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "[Error] Ingrese una nota valida entre 0.0 y 5.0: ";
        cin >> nota;
    }

    cout << "Numero de creditos: ";
    cin >> cred;
    while (cin.fail() || cred <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "[Error] Ingrese un numero entero de creditos mayor a 0: ";
        cin >> cred;
    }

    // Guardar en vectores
    nombres.push_back(nombre);
    notas.push_back(nota);
    creditos.push_back(cred);

    // Guardar en la matriz bidimensional [fila][columna]
    matrizDatos[totalFilas][0] = nota;
    matrizDatos[totalFilas][1] = (double)cred;
    totalFilas++;

    // Persistencia en archivo de texto (modo append para no borrar sesiones previas)
    ofstream archivoAsignaturas("asignaturas.txt", ios::app);
    if (archivoAsignaturas.is_open()) {
        archivoAsignaturas << nombre << " " << nota << " " << cred << endl;
        archivoAsignaturas.close();
        cout << "[OK] Asignatura guardada en la sesion y en 'asignaturas.txt'." << endl;
    } else {
        cout << "[Error] No se pudo abrir 'asignaturas.txt' para guardar los datos." << endl;
    }
}

// 3. Función recursiva sobre la matriz: suma (nota * creditos)
double sumarPonderadoRec(const double matrizDatos[][2], int filaActual, int totalFilas) {
    if (filaActual == totalFilas) {
        return 0.0;
    }
    double ponderadoFila = matrizDatos[filaActual][0] * matrizDatos[filaActual][1];
    return ponderadoFila + sumarPonderadoRec(matrizDatos, filaActual + 1, totalFilas);
}

// 4. Función recursiva sobre la matriz: suma total de créditos
int sumarCreditosRec(const double matrizDatos[][2], int filaActual, int totalFilas) {
    if (filaActual == totalFilas) {
        return 0;
    }
    return (int)matrizDatos[filaActual][1] + sumarCreditosRec(matrizDatos, filaActual + 1, totalFilas);
}

// 5. Calcula el P.A.P.A. de la sesión, lo guarda en memoria y lo exporta a 'historial_papa.txt'
void calcularYGuardarPapaSesion(const double matrizDatos[][2], int totalFilas, vector<double>& historialPapaSesion) {
    if (totalFilas == 0) {
        cout << "\n[Aviso] No hay asignaturas registradas en esta sesion. Agregue al menos una primero." << endl;
        return;
    }

    double sumaPonderada = sumarPonderadoRec(matrizDatos, 0, totalFilas);
    int totalCreditos = sumarCreditosRec(matrizDatos, 0, totalFilas);
    double papa = sumaPonderada / totalCreditos;

    historialPapaSesion.push_back(papa);


    cout << "\n-----------------------------------------" << endl;
    cout << "P.A.P.A. de la sesion actual: " << papa << endl;
    cout << "Creditos acumulados en sesion: " << totalCreditos << endl;
    cout << "-----------------------------------------" << endl;

    // Guardar P.A.P.A. calculado en archivo histórico
    ofstream archivoPapa("historial_papa.txt", ios::app);
    if (archivoPapa.is_open()) {
        archivoPapa  << papa << endl;
        archivoPapa.close();
        cout << "[OK] P.A.P.A. registrado en 'historial_papa.txt'." << endl;
    } else {
        cout << "[Error] No se pudo abrir 'historial_papa.txt'." << endl;
    }
}

// 6. Muestra la tabla de asignaturas y los P.A.P.A. calculados durante la sesión actual
void mostrarResumenSesion(const vector<string>& nombres, const double matrizDatos[][2], int totalFilas, const vector<double>& historialPapaSesion) {
    cout << "\n=========================================" << endl;
    cout << "       RESUMEN DE LA SESION ACTUAL       " << endl;
    cout << "=========================================" << endl;

    if (totalFilas == 0) {
        cout << "Aun no has registrado asignaturas en esta sesion." << endl;
    } else {
        cout << "Asignatura\t\tNota\tCreditos\tEstado" << endl;
        cout << "---------------------------------------------------------" << endl;

        for (int i = 0; i < totalFilas; i++) {
            string estado;
            if (matrizDatos[i][0] >= 3.0) {
                estado = "Aprobada";
            } else {
                estado = "Reprobada";
            }

            cout << nombres[i] << "\t\t"
                 << matrizDatos[i][0] << "\t"
                 << (int)matrizDatos[i][1] << "\t\t"
                 << estado << endl;
        }
    }

    cout << "\n--- Historial de P.A.P.A. en esta sesion ---" << endl;
    if (historialPapaSesion.empty()) {
        cout << "No se ha calculado ningun P.A.P.A. en esta sesion." << endl;
    } else {
        for (int i = 0; i < (int)historialPapaSesion.size(); i++) {
            cout << "Calculo #" << (i + 1) << ": " << historialPapaSesion[i] << endl;
        }
    }
    cout << "=========================================" << endl;
}
