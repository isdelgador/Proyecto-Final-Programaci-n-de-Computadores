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


// --- Section (Isaac) --- Cálculo Rápido (Recursivo - Sin guardar en archivo)
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Prototipos de funciones
double sumarPonderadoRecursivo(const vector<double>& notas, const vector<int>& creditos, int indice);
int sumarCreditosRecursivo(const vector<int>& creditos, int indice);
string obtenerClasificacionUNAL(double papa);
void calculoRapido();

int main() {
    calculoRapido();
    return 0;
}

// 1. FUNCIÓN RECURSIVA: Calcula Σ(nota_i * creditos_i) desde 'indice' hasta el final
double sumarPonderadoRecursivo(const vector<double>& notas, const vector<int>& creditos, int indice) {
    // Caso base: cuando el índice alcanza el tamaño del vector, no quedan materias por sumar
    if (indice == (int)notas.size()) {
        return 0.0;
    }

    // Paso recursivo: multiplica nota * créditos actuales y suma el resultado del resto del vector
    return (notas[indice] * creditos[indice]) + sumarPonderadoRecursivo(notas, creditos, indice + 1);
}

// 2. FUNCIÓN RECURSIVA: Calcula Σ(creditos_i) desde 'indice' hasta el final
int sumarCreditosRecursivo(const vector<int>& creditos, int indice) {
    // Caso base: no quedan créditos por acumular
    if (indice == (int)creditos.size()) {
        return 0;
    }

    // Paso recursivo: créditos actuales + suma recursiva de los siguientes
    return creditos[indice] + sumarCreditosRecursivo(creditos, indice + 1);
}

// 3. Función auxiliar: Clasifica el P.A.P.A. según la escala de referencia UNAL (0.0 - 5.0)
string obtenerClasificacionUNAL(double papa) {
    if (papa >= 4.6) {
        return "Muy superior / Excelente";
    } else if (papa >= 4.1) {
        return "Superior";
    } else if (papa >= 3.6) {
        return "Satisfactorio";
    } else if (papa >= 3.0) {
        return "Suficiente (Aprobado)";
    } else {
        return "Insuficiente (No aprobado)";
    }
}

// 4. Función principal del módulo Cálculo Rápido (no escribe en archivos)
void calculoRapido() {
    int cantidadMaterias;

    cout << "\n=========================================" << endl;
    cout << "      CALCULO RAPIDO DE P.A.P.A (UNAL)   " << endl;
    cout << "  (Modo simulacion: no guarda historial) " << endl;
    cout << "=========================================" << endl;
    cout << "Ingrese la cantidad de asignaturas a simular: ";
    cin >> cantidadMaterias;

    while (cin.fail() || cantidadMaterias <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "[Error] Ingrese un numero entero mayor a 0: ";
        cin >> cantidadMaterias;
    }

    // Vectores para almacenar los datos ingresados
    vector<string> nombres(cantidadMaterias);
    vector<double> notas(cantidadMaterias);
    vector<int> creditos(cantidadMaterias);

    for (int i = 0; i < cantidadMaterias; i++) {
        cout << "\n--- Asignatura #" << (i + 1) << " ---" << endl;
        cout << "Nombre de la asignatura (sin espacios, ej. Calculo_I): ";
        cin >> nombres[i];

        // Validación de nota en escala UNAL (0.0 a 5.0)
        cout << "Calificacion definitiva (0.0 - 5.0): ";
        cin >> notas[i];
        while (cin.fail() || notas[i] < 0.0 || notas[i] > 5.0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "[Error] La nota debe estar entre 0.0 y 5.0. Intente de nuevo: ";
            cin >> notas[i];
        }

        // Validación de créditos (> 0)
        cout << "Numero de creditos: ";
        cin >> creditos[i];
        while (cin.fail() || creditos[i] <= 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "[Error] Los creditos deben ser un entero positivo. Intente de nuevo: ";
            cin >> creditos[i];
        }
    }

    // Llamado a las funciones recursivas
    double sumaPonderada = sumarPonderadoRecursivo(notas, creditos, 0);
    int totalCreditos = sumarCreditosRecursivo(creditos, 0);
    double papa = sumaPonderada / totalCreditos;

    // Resumen detallado en consola
    cout << "\n=========================================" << endl;
    cout << "         RESUMEN DE SIMULACION           " << endl;
    cout << "=========================================" << endl;
    cout << "Suma ponderada total : " << sumaPonderada << endl;
    cout << "Total creditos       : " << totalCreditos << endl;
    cout << "P.A.P.A. Calculado   : " << papa << endl;
    cout << "Escala UNAL          : " << obtenerClasificacionUNAL(papa) << endl;
    cout << "=========================================" << endl;
}

