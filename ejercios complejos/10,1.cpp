#include <iostream>
using namespace std;

class Nodo
{

public:
    int num;
    Nodo *siguiente;
    Nodo(int n)
    {
        num = n;
        siguiente = nullptr;
    };
};

class lista
{
private:
    Nodo *cabeza;

    void insetar(Nodo *&nodo, int n)
    {
        if (nodo->siguiente == nullptr)
        {
            nodo->siguiente = new Nodo(n);
            return;
        }
        else
        {
            insetar(nodo->siguiente, n);
        }
    }
    void mostrar(Nodo *nodo)
    {
        if (nodo == nullptr)
        {
            cout << "nullptr" << endl;
            return;
        }

        else
        {
            cout << nodo->num << "--->";
            mostrar(nodo->siguiente);
        }
    }

    void dele(Nodo *&nodo, int bus)
    {
        if (nodo==nullptr)
        {
            return;
        }
        
        dele(nodo->siguiente, bus);
        if (nodo->num > bus)
        {
            Nodo *temp = nodo;
            nodo = nodo->siguiente;
            delete temp;
            return;
        }
        
    }

public:
    lista() : cabeza(nullptr) {};

    void insertar(int num)
    {

        if (cabeza == nullptr)
        {
            cabeza = new Nodo(num);
            return;
        }
        else
        {
            insetar(cabeza, num);
        }
    }

    void m()
    {
        mostrar(cabeza);
    }
    void borrar(int num){
        dele(cabeza,num);
    }
};

int main()
{
    lista milista;

    milista.insertar(9);
    milista.insertar(2);
    milista.insertar(8);
    milista.insertar(4);
    milista.insertar(6);
    milista.insertar(7);
    milista.m();
    milista.borrar(5);
    milista.m();
}
