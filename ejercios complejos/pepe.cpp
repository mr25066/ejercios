#include <iostream>
#include <string>
using namespace std;

class Nodo
{

public:
    int Id;
    string Name;
    float Nota;
    Nodo *siguiente;

    Nodo(int id, string name, float nota)
    {
        Id = id;
        Name = name;
        Nota = nota;
        siguiente = nullptr;
    };
};

class lista
{
private:
    Nodo *cabeza;
    void agregar(Nodo *&nodo, int id, string name, float nota)
    {
        if (nodo == nullptr)
        {
            nodo = new Nodo(id, name, nota);
            return;
        }
        else
        {
            agregar(nodo->siguiente, id, name, nota);
        }
    }
    void mostra(Nodo *nodo)
    {
        if (nodo == nullptr)
        {
            return;
        }
        else
        {
            cout << "Id:" << nodo->Id << "\nNombre:" << nodo->Name << "\nNota:" << nodo->Nota << endl;
            cout<<"---------------------"<<endl;
            mostra(nodo->siguiente);
        }
    }
    void erase(Nodo *&nodo, int id)
    {
        if (nodo == nullptr)
        {
            return;
        }
        erase(nodo->siguiente, id);
        if (nodo->Id == id)
        {
            Nodo *temp = nodo;
            nodo = nodo->siguiente;
            delete temp;
        }
    }

    float suma(Nodo*nodo)
    {
         if (nodo == nullptr)
        {
            return 0;
        }

        return nodo->Nota + suma(nodo->siguiente);
    }

    int contatr(Nodo *nodo)
    {
        if (nodo == nullptr)
        {
            return 0;
        }
        return 1 + contatr(nodo->siguiente);
    }

public:
    lista() : cabeza(nullptr) {};
    void insertar(int id, string name, float nota)
    {
        if (cabeza == nullptr)
        {
            cabeza = new Nodo(id, name, nota);
            return;
        }
        else
        {
            agregar(cabeza, id, name, nota);
        }
    }
    void mostrar()
    {
        mostra(cabeza);
    }

    void borrar(int id)
    {
        erase(cabeza, id);
    }
    void promedio()
    {
        int contador = contatr(cabeza);
        if (contador == 0)
        {
            cout << "No hay estudiantes" << endl;
            return;
        }

        float promedio = suma(cabeza) / contador;
        cout << "El promedio es:" << promedio << endl;
    }
};

int main (){
    lista milista;
    milista.insertar(1,"pepe",9.9);
    milista.insertar(2,"Ana",10);
    milista.insertar(3,"chepe",0);
    milista.insertar(4,"Luis",5.9);
    milista.insertar(5,"zeus",9.9);
    milista.mostrar();
    milista.promedio();
    milista.borrar(3);
    milista.mostrar();
    milista.promedio();
    return 0;

}