#include <iostream>
#include <string>
using namespace std;

class Nodo
{

public:
    string Palabra;
    Nodo *siguente;

    Nodo(string p)
    {
        Palabra = p;
        siguente = nullptr;
    };
};

class lista
{
private:
    Nodo *cabeza;

    void insertar(Nodo *&nodo, string p)
    {
        if (nodo->siguente == nullptr)
        {
            nodo->siguente = new Nodo(p);
            return;
        }
        else
        {
            insertar(nodo->siguente, p);
        }
    }

    void mostrar(Nodo *nodo)
    {
        if (nodo == nullptr)
        {
            cout << "-nullptr" << endl;
            return;
        }
        else
        {
            cout << nodo->Palabra << "-";
            mostrar(nodo->siguente);
        }
    }

    void dele(Nodo *&nodo, string p)
    {
        if (nodo->Palabra == p)
        {
            Nodo *temp = nodo;
            nodo = nodo->siguente;
            delete temp ;
            return;
        }
        else
        {
            dele(nodo->siguente, p);
        }
    }

public:
    lista(/* args */) : cabeza(nullptr) {};

    void insetar(string pa)
    {
        if (cabeza == nullptr)
        {
            cabeza = new Nodo(pa);
            return;
        }
        else
        {
            insertar(cabeza, pa);
        }
    }

    void mostra(){
        mostrar(cabeza);
    }

  void borrar(string bus){
    dele(cabeza,bus);
  }
};

int main(){
    lista milista;
    milista.insetar("pepa");
    milista.insetar("pig");
    milista.insetar("encontro");
    milista.insetar("pu");
    milista.insetar("ta");
    milista.mostra();
    milista.borrar("pu");
    milista.mostra();
}
