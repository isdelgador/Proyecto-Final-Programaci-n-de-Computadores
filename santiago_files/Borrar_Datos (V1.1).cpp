#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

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


int main(){
    bool login=true;
Borrar_Datos(login);
Borrar_Datos(login);
Borrar_Datos(login==false);
}
