/*Reminder:
1. Originalidad, integridad y modularidad del codigo fuente.
2. Legibilidad y documentacion del codigo fuente (comentarios).
3. Creatividad.
4. Uso correcto de condicionales, ciclos, estructuras de datos, lectura y escritura
de archivos y funciones.
5. El programa debe funcionar por consola.
6. Implementacion de un menu interactivo.
7. Uso de arreglos, vectores y/o matrices.
8. Se permite el uso de librerias externas.
9. Uso de funciones: Minimo 5 funciones propias, al menos una debe ser funcion recursiva.*/

/*
 * Proyecto Final - Programacion de Computadores (UNAL)
 * Integrantes: Isaac David Delgado Rivera, Santiago Lopez Velandia
 * Nombre del proyecto: P.A.P.A (Promedio Aritmetico Ponderado Acumulado)
 */


#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <cctype>

using namespace std;

// Prototipos de funciones (las mias y las de Santiago para integrar despues)
void mostrarMenuPrincipal();

//----------INICIO REGISTRO USUARIO----------
void Registro_Usuario(){

        string nombre, carrera, usuario, contrasena;
        cout<<"-----Registro-----"<<endl;
        cout<<"Ingrese su nombre: "<<endl;
        cin.ignore(); //elimina el último buffer de entrada que queda en el cin (\n) para la siguiente escritura del archivo de forma correcta
        getline(cin,nombre); //lee una linea completa dada por el cin y lo guarda en la variable nombre

        cout<<endl;
        cout<<"Digite la carrera a la que pertenece: "<<endl;
        getline(cin,carrera);


        cout<<endl;
        cout<<"Digite su usuario: "<<endl;
        getline(cin,usuario);

   		//convertir el usuario a minusculas para evitar errores de comprobación
   		for(int i=0;i<usuario.size();i++){
   			char ch=usuario[i]; //toma cada caracter del usuario
   			usuario[i]=tolower(ch); //se utiliza tolower (pasar a minuscula) cada indice de la cadena de caracteres
   			//cout<<usuario<<endl; //comprobación para ver como todos los caracteres de usuario pasan a minuscula
		}

		cout<<endl;
        cout<<"Digite su contrasena: "<<endl;
        getline(cin,contrasena);

        //Primero, abre el archivo 'Registro.csv' como lectura para conocer si los datos (usuario) no son repetidos
        ifstream archivoLectura("Registro.csv");
		if(archivoLectura.is_open()){
			string linea;
			while(getline(archivoLectura,linea)){
				stringstream ss (linea);
				string nombre_str, carrera_str, usuario_str, contrasena_str;
				//separacion de texto en la linea separado por comas
				getline(ss,nombre_str,',');
				getline(ss,carrera_str,',');
				getline(ss,usuario_str,',');
				getline(ss,contrasena_str,',');

				//si el usuario digitado coincide con el usuario registrado en el archivo 'Registro.csv'
				if(usuario==usuario_str){
					cout<<"-----El usuario ya existe, intente nuevamente"<<endl;
					return; //sale de la función
				}
			}
			archivoLectura.close(); //Cierra el archivo de lectura de forma segura y poder trabajar con la escritura
		}

		//Si el usuario no es repetido procede con el almacenamiento de las variables en el archivo 'Registro.csv'
		ofstream archivoEscritura("Registro.csv",ios::app);
		if (archivoEscritura.is_open()){
			archivoEscritura<<nombre<<","; //guarda la variable nombre junto a una ',' para separarlo con los siguiente valores
			archivoEscritura<<carrera<<",";
			archivoEscritura<<usuario<<",";
			archivoEscritura<<contrasena<<"\n"; //genera un salto de linea para guardar el conjunto de datos separados por \n (no deja un \n en el buffer de entrada)
            cout<<"-----Usuario registrado exitosamente-----"<<endl;
			archivoEscritura.close(); //Cierra el archivo de escritura de forma segura
		}

        //----OTRA FORMA DE ALMACENAR DATOS-----
        //cin>>contrasena; //lee el dato ingresado por el usuario
		//archivo<<contrasena<<"\n" //registra el valor en el archivo y realiza un salto de linea, además, deja en el buffer de entrada un \n, si no se elimina, a la siguiente llamada saltará el primer cin ya que ese contiene un salto de linea
}
//----------FIN REGISTRO USUARIO----------

//----------INICIO INICIO SESION----------
bool Inicio_Sesion(bool login){
    if(login==true){
        cout<<"-----Ya se encuentra una sesion activa-----"<<endl;
    }else{
        ifstream archivo("Registro.csv");
        if (archivo.is_open()){
            string usuario, contrasena;

            cout<<"Digite su usuario: "<<endl;
            cin>>usuario;

            //convertir el usuario a minusculas para evitar errores de comprobación
            for(int i=0;i<usuario.size();i++){
                char ch=usuario[i]; //toma cada caracter del usuario
                usuario[i]=tolower(ch); //se utiliza tolower (pasar a minuscula) cada indice de la cadena de caracteres
                //cout<<usuario<<endl; //comprobación para ver como todos los caracteres de usuario pasan a minuscula
            }

            cout<<"Digite su contrasena: "<<endl;
            cin>>contrasena;

            string linea;
            bool check=false; //variable externa para mostrar mensaje y return
            while(getline(archivo,linea)){
                stringstream ss(linea);
                string nombre_str, carrera_str, usuario_str, contrasena_str;
                //separacion de texto en la linea separado por comas
                getline(ss,nombre_str,',');
                getline(ss,carrera_str,',');
                getline(ss,usuario_str,',');
                getline(ss,contrasena_str,',');

                //if para verificar si el usuario y contraseña digitada son iguales al usuario_str y contrasena_str de la linea actual
                if(usuario==usuario_str && contrasena==contrasena_str){
                    check=true;
                    break; //rompe el ciclo while
                }

    }//repite nuevamente el ciclo si existe otra linea

        archivo.close(); //cierra el archivo de registro ya que 1. Ya se leyeron todas las lineas 2. Ya se encontro el usuario correcto
        if(check==true){
            cout<<"-----Inicio correcto-----"<<endl;
            login=true;
        }else{
            cout<<"-----Inicio incorrecto, vuelva a intentar-----"<<endl;
        }

        }else{
            cout<<"-----NO SE HAN REGISTRADO USUARIOS-----";
        }
}
return login;
}
//----------FIN INICIO SESION------------

//----------INICIO CERRAR SESION----------
bool Cerrar_Sesion(bool login){
if (login==true){ //si el login es true (hay una sesión activa)
	login=false; //pasa a false
	cout<<"Se ha cerrado la sesion exitosamente"<<endl;
}else{
 	cout<<"No hay una sesion activa"<<endl;
}
return login;
}
//------------FIN CERRAR SESION----------

//---------.INICIO SESION ACTUAL----------
// Constante para el máximo de filas de la matriz estática de la sesión
const int MAX_MATERIAS = 100;

// Prototipos de funciones modulares
void sesionActual(bool login);
void agregarAsignatura(vector<string>& nombres, vector<double>& notas, vector<int>& creditos, double matrizDatos[][2], int& totalFilas);
double sumarPonderadoRec(const double matrizDatos[][2], int filaActual, int totalFilas);
int sumarCreditosRec(const double matrizDatos[][2], int filaActual, int totalFilas);
void calcularYGuardarPapaSesion(const double matrizDatos[][2], int totalFilas, vector<double>& historialPapaSesion);
void mostrarResumenSesion(const vector<string>& nombres, const double matrizDatos[][2], int totalFilas, const vector<double>& historialPapaSesion);
//----------FIN SESION ACTUAL


//----------INICIO HISTORIAL----------
// Constante para el máximo de registros en la matriz estática del historial
const int MAX_HISTORIAL = 500;

// Prototipos de funciones del módulo Historial
void verHistorial(bool login);
int cargarAsignaturasDesdeArchivo(vector<string>& nombres, double matrizHistorial[][2]);
double sumarPonderadoHistorialRec(const double matrizHistorial[][2], int fila, int totalFilas);
int sumarCreditosHistorialRec(const double matrizHistorial[][2], int fila, int totalFilas);
void mostrarTodoElHistorial(const vector<string>& nombres, const double matrizHistorial[][2], int totalFilas);
void mostrarPapaGlobalCarrera(const double matrizHistorial[][2], int totalFilas);
void mostrarMejorYPeorNota(const vector<string>& nombres, const double matrizHistorial[][2], int totalFilas);
void filtrarPorEstado(const vector<string>& nombres, const double matrizHistorial[][2], int totalFilas, bool buscarAprobadas);
//----------FIN HISTORIAL----------

//----------INICIO CALCULO RAPIDO------------
double sumarPonderadoRecursivo(const vector<double>& notas, const vector<int>& creditos, int indice);
int sumarCreditosRecursivo(const vector<int>& creditos, int indice);
string obtenerClasificacionUNAL(double papa);
void calculoRapido();
//----------FIN CALCULO RAPIDO----------

//----------INICIO BORRAR DATOS------------
void Borrar_Datos(bool login){
    if(login==true){

        bool ver_asignaturas=false;
        bool ver_papa=false;

        ifstream archivo("asignaturas.txt");
        if(archivo.good()){
            archivo.close();
            ver_asignaturas=true;
        }else{cout<<"No existe un archivo con asignaturas, notas o creditos almacenados"<<endl;}

        ifstream archivo2("historial_papa.txt");
        if (archivo2.good()){
            archivo2.close();
            ver_papa=true;
        }else{cout<<"No existe un archivo con calculos de P.A.P.A almacenados"<<endl;}

        if (ver_asignaturas || ver_papa){
            int delete_opc;
            cout<<"¿Esta seguro que desea eliminar los datos registrados?"<<endl;
            cout<<"1. Si"<<endl;
            cout<<"2. No"<<endl;
            cin>>delete_opc;

            // Validacion basica si el usuario ingresa letras en vez de numeros
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                delete_opc = 0;
            }

            switch(delete_opc){
                case 1: {
                    if (ver_asignaturas) remove("asignaturas.txt"); //si ver_asignaturas es true elimina el archivo
                    if (ver_asignaturas==true){
                        cout<<"Datos de asignaturas, materias y creditos eliminadas de forma exitosa"<<endl;
                    }else{
                        cout<<"El archivo de asignaturas, materias y creditos no existe o ha sido eliminado"<<endl;
                    }
                    if (ver_papa) remove("historial_papa.txt"); //si ver_papa es true elimina el archivo
                    if(ver_papa==true){
                        cout<<"Datos de P.A.P.A.S eliminados de fomra exitosa"<<endl;
                    }else{
                        cout<<"El archivo de P.A.P.A no existe o ha sido eliminado"<<endl;
                    }

                    break;

                    }
                case 2: //caso 2 para cancelar la eliminacion del archivo
                    cout<<"Cancelando eliminacion de datos"<<endl;
                    return;
                default: //default en caso de que el usuario digite una opcion diferente
                    cout<<"Digite una opcion valida"<<endl;
                    break;
            }
        }
    }else{ //else en caso de que el usuario no se haya logeado anteriormente
        cout<<"Debe iniciar sesión para eliminar datos"<<endl;
    }
}
//------------FIN BORRAR DATOS------------

int main() {
    int opcionMenu = 0;
    bool login=false;

    // Arreglo estatico con las opciones del menÃº principal
    string opcionesMenu[8] = {
        "1. Registro",
        "2. Inicio de sesion",
        "3. Sesión actual ",
        "4. Historial",
        "5. Calculo rapido",
        "6. Cerrar sesion",
        "7. Borrar data",
        "8. Salir"
    };

    do {
        cout << "\n=========================================" << endl;
        cout << "     BIENVENIDO AL PROGRAMA P.A.P.A      " << endl;
        cout << "=========================================" << endl;

        // Recorrido del arreglo de opciones
        for (int i = 0; i < 8; i++) {
            cout << opcionesMenu[i] << endl;
        }

        cout << "Digite la opcion (1-8): ";
        cin >> opcionMenu;

        // Validacion basica si el usuario ingresa letras en vez de numeros
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            opcionMenu = 0;
        }

        switch (opcionMenu) {
            case 1:
                Registro_Usuario();
                break;
            case 2:
                login=Inicio_Sesion(login);
                break;
            case 3:
                sesionActual(login);
                break;
            case 4:
                verHistorial(login);
                break;
            case 5:
                calculoRapido();
                break;
            case 6:
                login=Cerrar_Sesion(login);
                break;
            case 7:
                Borrar_Datos(login);
                break;
            case 8:
                cout << "\nGracias por usar el programa P.A.P.A. Hasta pronto" << endl;
                break;
            default:
                cout << "\n[Error] Opcion invalida. Por favor digite un numero entre 1 y 6." << endl;
                break;
        }

    } while (opcionMenu != 8);

    return 0;
}

//---------INICIO FUNCION SESION ACTUAL----------
// 1. Función principal de la Sesión Actual con submenú interactivo
void sesionActual(bool login) {
    if (login==true){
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
    }else{
    cout<<"Tiene que iniciar sesion para acceder"<<endl;
    }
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
    matrizDatos[totalFilas][1] = cred;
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
        cout << "Asignatura\tNota\tCreditos\tEstado" << endl;
        cout << "---------------------------------------------------------" << endl;

        for (int i = 0; i < totalFilas; i++) {
            string estado;
            if (matrizDatos[i][0] >= 3.0) {
                estado = "Aprobada";
            } else {
                estado = "Reprobada";
            }

            cout << nombres[i] <<"\t\t"
                 << matrizDatos[i][0] <<"\t\t"
                 << (int)matrizDatos[i][1] <<"\t"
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
//---------FIN FUNCION SESION ACTUAL----------

//----------INICIO HISTORIAL----------
// 1. Menú interactivo del módulo Historial
void verHistorial(bool login) {
    if(login==true){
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
    }else{
    cout<<"Tiene que iniciar sesion para acceder"<<endl;
    }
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
            cout << nombres[i] << "\t\t\t"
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
//----------FIN HISTORIAL----------


//----------INICIO CALCULO RAPIDO---------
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
//----------FIN CALCULO RAPIDO----------
