#include <iostream>
using namespace std;

class Nodo
{
public:
    int Num;
    int X;
    Nodo *siguiente;

    Nodo(int num, int x)
    {
        Num = num;
        X = x;
        siguiente = nullptr;
    };
};

class lista
{
private:
    Nodo *cabeza;

    void Insertar(Nodo *&nodo, int num, int x)
    {
        if (nodo->siguiente == nullptr)
        {
            nodo->siguiente = new Nodo(num, x);
            return;
        }
        else
        {
            Insertar(nodo->siguiente, num, x);
        }
    }
    void mostrar(Nodo *nodo)
    {
        if (nodo == nullptr)
        {
            cout << "=" << endl;
            return;
        }
        else
        {
            cout << nodo->Num << "." << nodo->X << "--";
            mostrar(nodo->siguiente);
        }
    }

public:
    lista(/* args */) : cabeza(nullptr) {};

    void insetar(int num, int x)
    {
        if (cabeza == nullptr)
        {
            cabeza = new Nodo(num, x);
            return;
        }
        else
        {
            Insertar(cabeza, num, x);
        }
    }

    void mostra()
    {
        mostrar(cabeza);
    }
};

int main()
{
    lista milista;
    milista.insetar(12, 2);
    milista.insetar(5, 1);
    milista.insetar(2, 0);
    milista.mostra();
}
