#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>
using namespace std;

void Registro_Usuario(){
       
        string nombre, carrera, usuario, contrasena;
        cout<<"-----Registro-----"<<endl;
        cout<<"Ingrese su nombre: "<<endl;
        cin.ignore();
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
		//cin.ignore(); //elimina el último buffer de entrada que queda en el cin (\n) para la siguiente escritura del archivo de forma correcta

}


bool Inicio_Sesion(){
	string usuario, contrasena;
	cout<<"Digite su usuario: "<<endl;
	cin>>usuario;
	
	cout<<"Digite su contraseña: "<<endl;
	cin>>contrasena;
	
	
}

int main (){
	bool login=false;
    Ver_Registro();
    Ver_Registro();
        //Starting
        //data on an out file will be compared with the registered data by user
}
