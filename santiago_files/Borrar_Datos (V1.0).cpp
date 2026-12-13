#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

void Borrar_Datos(bool login){
    if(login==true){
        ifstream archivo("Registro.txt");
        if(archivo.good()){ //Comprueba si el archivo esta lista para utilizarse (o existe)
            archivo.close();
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
                    int eliminacion= remove("Registro.txt");
                    if(eliminacion==0){ //cuando eliminacion es '0' indica que el archivo se elimino correctamente
                        cout<<"El archivo ha sido eliminado de forma exitosa"<<endl;    
                        break;
                    }else{ //else en caso de que eliminacion sea diferente a '0'
                        cout<<"El archivo no se pudo eliminar, intente nuevamente"<<endl;
                        break;
                    }
                }
                case 2: //caso 2 para cancelar la eliminacion del archivo
                    cout<<"Cancelando eliminacion de datos"<<endl;
                    return;
                default: //default en caso de que el usuario digite una opcion diferente
                    cout<<"Digite una opcion valida"<<endl;
                    break;
            }
        }else{//si archivo.good() es false, implica que el archivo no existe o no se guardo correctamente
            cout<<"No existe un archivo con datos almacenados"<<endl;
        }
    }else{ //else en caso de que el usuario no se haya logeado anteriormente
        cout<<"Debe iniciar sesión para eliminar datos"<<endl;
    }
}


int main(){
    bool login=true;
Borrar_Datos(login);
Borrar_Datos(login);
Borrar_Datos(login==false);
}
