#include <iostream>
using namespace std;
//Functions
    //Register
    //Starting
    //Story
    //Fast Calculation

int main (){
    int opcion_menu;
    //GENERAL MENU
        cout<<"-----Bienvenido al programa P.A.P.A-----"<<endl;
        cout<<"Digite la opción:" <<endl;
        cout<<"1. Registro"<<endl;
        cout<<"2. Inicio de sesión"<<endl;
        cout<<"3. Historial"<<endl;
        cout<<"4. Cálculo rapido"<<endl;
        cout<<"5. Borrar data"<<endl;
        cout<<"6. Salir"<<endl;
        cin>>opcion_menu;

        while(opcion_menu>=1 && opcion_menu<=6){
            if(opcion_menu==1){
            //Register
            //cout and cin, data on an out file
        }
            else if(opcion_menu==2){
            //Starting
                //data on an out file will be compared with the registered data by user
                    //Content (current session)
                        /*1. Add values(grade, subject, credits) per semester
                        2.Calculate the P.A.P.A with the data was given
                        3. See summary of the information was sent by the current session
                          */
        }
            else if(opcion_menu==3){
            /*Story
                Content
                    1.Visualize all the info of the file(grade, subject, credits, P.A.P.A)
                    2.ORIGINAL P.A.P.A  (P.A.P.A all degree)
                    3.Filters
                        a) The best grade.
                        b) The worst grade
                        c) Failed grades.
                        d) Passed grades.
                    */
        }
            else if(opcion_menu==4){
            //Fast Calculation (this will not saved on the out file)
        }
            else if(opcion_menu==5){
            //Delete data
        }
            else{
                cout<<"Gracias por usar el programa"<<endl;
            }

    }
}
