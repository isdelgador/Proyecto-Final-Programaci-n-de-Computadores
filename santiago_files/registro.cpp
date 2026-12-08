/*Reminder:
1. Originalidad, integridad y modularidad del c√≥digo fuente.
2. Legibilidad y documentaci√≥n del c√≥digo fuente (comentarios).
3. Creatividad.
4. Uso correcto de condicionales, ciclos, estructuras de datos, lectura y escritura
de archivos y funciones.
5.El programa debe funcionar por consola.
6. Implementaci√≥n de un men√∫ interactivo.
7.Uso de arreglos, vectores y/o matrices.
8.Se permite el uso de librer√≠as externas.
9.Uso de funciones: M√≠nimo 5 funciones propias, al menos una debe ser
funci√≥n recursiva.*/
#include <iostream>
#include <fstream>
using namespace std;
void Registro(){
   
    ofstream archivo("Registro.csv", ios::app); //abre el archivo (si no existe, lo crea) para escritura, el ios::app escribe datos sin borrar los guardados anteriormente
    if (archivo.is_open()){
        string nombre, carrera, usuario, contrasena;
        cout<<"-----Registro-----"<<endl;
        cout<<"øC˙al es tu nombre?: "<<endl;
        getline(cin,nombre); //lee una linea completa dada por el cin y lo guarda en la variable nombre
        archivo<<nombre<<","; //guarda la variable nombre junto a una ',' para separarlo con los siguiente valores
       
   
        cout<<endl;
        cout<<"øA que carrera perteneces?: "<<endl;
        getline(cin,carrera);
        archivo<<carrera<<",";
   
        cout<<endl;
        cout<<"Digita tu usuario: "<<endl;
        getline(cin,usuario);
        archivo<<usuario<<",";
   
        cout<<endl;
        cout<<"Digita tu contraseÒa: "<<endl;
        getline(cin,contrasena);
        archivo<<contrasena<<"\n"; //genera un salto de linea para guardar el conjunto de datos separados por \n (no deja un \n en el buffer de entrada)
        archivo.close(); //cierra el archivo de forma segura
        
        //----OTRA FORMA DE ALMACENAR DATOS-----
        //cin>>contrasena; //lee el dato ingresado por el usuario 
		//archivo<<contrasena<<"\n" //registra el valor en el archivo y realiza un salto de linea, adem·s, deja en el buffer de entrada un \n, si no se elimina, a la siguiente llamada saltar· el primer cin ya que ese contiene un salto de linea
		//cin.ignore(); //elimina el ˙ltimo buffer de entrada que queda en el cin (\n) para la siguiente escritura del archivo de forma correcta
        
       
    }
}

bool Inicio_Sesion(){
	string usuario, contrasena;
	cout<<"Digite su usuario: "<<endl;
	cin>>usuario;
	
	cout<<"Digite su contraseÒa: "<<endl;
	cin>>contrasena;
	
	
}

int main (){
	bool login=false;
    Registro();
    Registro();
        //Starting
        //data on an out file will be compared with the registered data by user
}
