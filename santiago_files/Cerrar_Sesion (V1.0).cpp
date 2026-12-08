#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

bool Cerrar_Sesion(bool login){
if (login==true){ //si el login es true (hay una sesión activa)
	login=false; //pasa a false
	cout<<"Se ha cerrado la sesión exitosamente";
}else{
 	cout<<"No hay una sesión activa";
}
return login;
}


int main(){
	bool login=false;
	login=Cerrar_Sesion(login);
	cout<<login;
}
