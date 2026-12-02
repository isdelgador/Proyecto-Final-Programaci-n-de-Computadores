#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

bool Inicio_Sesion(bool login){
	ifstream archivo("Registro.csv"); 
	if (archivo.is_open()){ 
		string usuario, contrasena;

		cout<<"Digite su usuario: "<<endl;
		cin>>usuario;

		cout<<"Digite su contraseña: "<<endl;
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
	cout<<"Inicio correcto";
	login=true;
}else{
	cout<<"Inicio incorrecto, vuelva a intentar";
}

}else{
	cout<<"No se han registrado usuarios";
}

return login;
}

bool Cerrar_Sesion(bool login){
if (login==true){ //si el login es true (hay una sesión activa)
	login=false; //pasa a false
	cout<<"Se ha cerrado la sesión exitosamente";
}else{
 	cout<<"No hay una sesión activa";
}
return login;
}

int main()
{
bool login=false;
login=Inicio_Sesion(login);
cout<<login;

login=Cerrar_Sesion(login);
cout<<login;

}
