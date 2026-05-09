#include <iostream>
#include <string>
#include <conio.h>
using namespace std;

struct estudiante
{
    string nombre;
    int matricula;
    float promedio;
}estudiantes[3];



int main(){

for (int i = 0; i < 3; i++)
{
    cout<<"Escriba el Nombre del Estudiante #"<<i+1<<endl;
    getline(cin,estudiantes[i].nombre);

    cout<<"Escriba la Matricula del Estudiante #"<<i+1<<endl;
    cin>>estudiantes[i].matricula;

    cout<<"Escriba el promedio del Estudiante #"<<i+1<<endl;
    cin>>estudiantes[i].promedio;
}
for (int i = 0; i < 3; i++)
{
    cout<<"Estudiante #"<<i<<endl;
    cout<<"Nombre:"<<estudiantes[i].nombre<<endl;
    cout<<"Matricula:"<<estudiantes[i].matricula<<endl;
    cout<<"Promedio:"<<estudiantes[i].promedio<<endl;

}
getch();
return 0;

}