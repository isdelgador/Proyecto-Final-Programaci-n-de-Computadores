**INTEGRANTES**

* Isaac David Delgado Rivera (isdelgador@unal.edu.co)
* Santiago López Velandia (sanlopezve@unal.edu.co)



**NOMBRE DEL PROYECTO**

Programa P.A.P.A



**DESCRIPCIÓN DEL PROYECTO**

Aplicación de consola desarrollada en C++ para gestionar, simular y calcular el Promedio Aritmético Ponderado Acumulado (P.A.P.A.) de estudiantes de la Universidad Nacional de Colombia.



**FUNCIONALIDADES PRINCIPALES**

* Gestión de Usuarios: Registro e inicio/cierre de sesión con persistencia en Registro.csv.
* Sesión Actual: Permite registrar asignaturas (nombre, nota de 0.0 a 5.0 y créditos), calcular el P.A.P.A. de la sesión mediante recursividad y guardar los datos en asignaturas.txt e historial\_papa.txt.
* Historial Académico: Consulta todas las materias guardadas, calcula el P.A.P.A. global de la carrera, identifica la nota mayor/menor y filtra asignaturas aprobadas (>= 3.0) o reprobadas (< 3.0).
* Cálculo Rápido: Modo de simulación sin inicio de sesión ni guardado en archivos; clasifica el promedio según la escala UNAL.
* Administración de Datos: Opción para eliminar los archivos locales de asignaturas y promedios registrados.



**COMPILACIÓN Y EJECUCIÓN**

1. Compilar el código fuente (requiere un compilador como g++):



&#x09;g++ "Programa P.A.P.A.cpp" -o papa



2\. Ejecutar el programa:

* En Linux/macOS: ./papa
* En Windows: papa.exe



**NOTAS DE USO**

* Nombres de asignaturas: Ingresar sin espacios (ej. Calculo\_Diferencial o Programacion) para evitar errores de lectura en los archivos planos.
* Archivos generados: El programa crea automáticamente Registro.csv, asignaturas.txt e historial\_papa.txt en el mismo directorio donde se ejecute.

