#include <iostream>
#include <string>
#include <limits>
#include <conio.h>
using namespace std;

struct libro
{
    string titulo;
    string autor;
    int publicacion;
    float precio;
}libros[5];

void llenar (libro* coleccion, int tamanio){
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < tamanio; i++)
    {
        cout<<"Libro #"<<i+1<<endl;
        do
        {
            cout<<"Titulo"<<endl;
            getline(cin,coleccion[i].titulo);
        } while (coleccion[i].titulo.empty());

        do
        {
            cout<<"Autor"<<endl;
            getline(cin,coleccion[i].autor);
        } while (coleccion[i].autor.length()<4);

        do
        {
            cout<<"Fecha de publicacion"<<endl;
            cin>>coleccion[i].publicacion;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } while (coleccion[i].publicacion>2500 || coleccion[i].publicacion<1500);
        
        do
        {
              cout<<"Precio"<<endl;
              cin>>coleccion[i].precio;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } while (coleccion[i].precio<=0);
        
        
    }
    


}

void mostrar (libro* coleccion ,int tamanio){

    for (int i = 0; i < tamanio; i++)
    {
        cout<<"Libro #"<<i+1<<endl;
        cout<<"TITULO:"<<coleccion[i].titulo<<endl;
        cout<<"AUTOR:"<<coleccion[i].autor<<endl;
        cout<<"FECHA DE PUBLICACION:"<<coleccion[i].publicacion<<endl;
        cout<<"PRECIO:"<<coleccion[i].precio<<endl;

    }
    

}

void buscar_por_nombre(libro* coleccion, int tamanio){
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
string nombre;
bool bandera=false;
cout<<"Ingresa el titulo del libro"<<endl;
getline(cin,nombre);

for (int i = 0; i < tamanio; i++)
{
   if (nombre==coleccion[i].titulo)
   {
     cout<<"TITULO:"<<coleccion[i].titulo<<endl;
        cout<<"AUTOR:"<<coleccion[i].autor<<endl;
        cout<<"FECHA DE PUBLICACION:"<<coleccion[i].publicacion<<endl;
        cout<<"PRECIO:"<<coleccion[i].precio<<endl;

    bandera=true;
   }
  
}
 if (!bandera)
    {
        cout << "Lo siento, el libro '" << nombre << "' no fue encontrado." << endl;
    }

}

int main(){
    int p;
    
    llenar(libros,5);
    do
    {
        cout<<"LISTA DE OPCIONES"<<endl;
        cout<<"1.MOSTRAR LIBROS"<<endl;
        cout<<"2.BUSCAR LIBRO"<<endl;
        cout<<"3.SALIR"<<endl;
        cin>>p;
        switch (p)
        {
        case 1:
            mostrar(libros,5);
            break;
        
        case 2:
            buscar_por_nombre(libros,5);
            break;
        default:
           cout<<"No existe esa opcion"<<endl;
            break;
        }
    } while (p!=3);
    
    getch();
    return 0;
   
  
}