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

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cctype>

using namespace std;

// Prototipos de funciones (las mias y las de Santiago para integrar despues)
void mostrarMenuPrincipal();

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
			
			archivoEscritura.close(); //Cierra el archivo de escritura de forma segura
		}
        
        //----OTRA FORMA DE ALMACENAR DATOS-----
        //cin>>contrasena; //lee el dato ingresado por el usuario 
		//archivo<<contrasena<<"\n" //registra el valor en el archivo y realiza un salto de linea, además, deja en el buffer de entrada un \n, si no se elimina, a la siguiente llamada saltará el primer cin ya que ese contiene un salto de linea 
}

bool Inicio_Sesion(bool login){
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

return login;
}

bool Cerrar_Sesion(bool login){
if (login==true){ //si el login es true (hay una sesión activa)
	login=false; //pasa a false
	cout<<"Se ha cerrado la sesion exitosamente"<<endl;
}else{
 	cout<<"No hay una sesion activa"<<endl;
}
return login;
}
         
void sesionActual();           // Isaac
void verHistorial();           // Santiago
void calculoRapido();          // Isaac
void borrarDatos();            // Santiago y Isaac

int main() {
    int opcionMenu = 0;
    bool login=false;

    // Arreglo estatico con las opciones del menÃº principal
    string opcionesMenu[7] = {
        "1. Registro",
        "2. Inicio de sesion (Sesion Actual)",
        "3. Historial",
        "4. Calculo rapido",
        "5. Cerrar sesion",
        "5. Borrar data",
        "7. Salir"
    };

    do {
        cout << "\n=========================================" << endl;
        cout << "     BIENVENIDO AL PROGRAMA P.A.P.A      " << endl;
        cout << "=========================================" << endl;

        // Recorrido del arreglo de opciones
        for (int i = 0; i < 7; i++) {
            cout << opcionesMenu[i] << endl;
        }

        cout << "Digite la opcion (1-7): ";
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
                ///verHistorial();
                break;
            case 4:
                //calculoRapido();
                break;
            case 5:
                login=Cerrar_Sesion(login);
                break;
            case 6:
                //borrarDatos();
                break;
            case 7:
                cout << "\nGracias por usar el programa P.A.P.A. Hasta pronto" << endl;
                break;
            default:
                cout << "\n[Error] Opcion invalida. Por favor digite un numero entre 1 y 6." << endl;
                break;
        }

    } while (opcionMenu != 7);

    return 0;
}
