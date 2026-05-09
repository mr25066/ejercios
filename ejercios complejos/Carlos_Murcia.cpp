#include <iostream>
using namespace std;

class Nodosimple
{
public:
    int NUM;
    Nodosimple *siguente;
    Nodosimple(int num)
    {
        NUM = num;
        siguente = nullptr;
    };
};

class NodoDoble
{
public:
    int Numero;
    NodoDoble *suiente;
    NodoDoble *anterior;
    NodoDoble(int n)
    {
        Numero = n;
        suiente = nullptr;
        anterior = nullptr;
    };
};

class lista
{
private:
    Nodosimple *cabeza;

    void mostar(Nodosimple *&nodo)
    {
        if (nodo == nullptr)
        {
            cout << "-----NULLPTR" << endl;
            return;
        }
        else
        {
            cout << "-----" << nodo->NUM;
            mostar(nodo->siguente);
        }
    }

    void liberarRec(Nodosimple *&nodo)
    {
        if (nodo == nullptr)
        {
            return;
        }
        liberarRec(nodo->siguente);
        delete nodo;
        nodo = nullptr;
    }

public:
    lista() : cabeza(nullptr) {};

    void insertar(int num)
    {
        Nodosimple *nuevoNodo = new Nodosimple(num);
        if (cabeza == nullptr)
        {
            cabeza = nuevoNodo;
            return;
        }

        Nodosimple *actual = cabeza;
        while (actual->siguente != nullptr)
        {
            actual = actual->siguente;
        }
        actual->siguente = nuevoNodo;
    }

    void Mostar()
    {
        cout << "Normal" << endl;
        mostar(cabeza);
    }

    Nodosimple *obtenercabeaza()
    {
        return cabeza;
    }

    ~lista()
    {
        liberarRec(cabeza);
    };
};

// ✅ versión corregida de invertir()
NodoDoble *invertir(Nodosimple *cabezan, NodoDoble *&cola)
{
    if (cabezan == nullptr)
    {
        return nullptr;
    }

    // llamada recursiva hasta el final
    NodoDoble *nuevacabeza = invertir(cabezan->siguente, cola);

    // crear el nuevo nodo doble
    NodoDoble *nodo = new NodoDoble(cabezan->NUM);

    if (cola == nullptr) // ✅ corregido: comparación en lugar de asignación
    {
        cola = nodo;
    }
    else
    {
        cola->suiente = nodo;
        nodo->anterior = cola;
        cola = nodo;
    }

    // devolver la cabeza de la lista doble
    return (nuevacabeza == nullptr) ? nodo : nuevacabeza;
}

void imprimir(NodoDoble *cabeza)
{
    NodoDoble *actual = cabeza;
    cout << "Lista Invertida " << endl;
    while (actual != nullptr)
    {
        cout << actual->Numero;
        if (actual->suiente != nullptr)
        {
            cout << " <-> ";
        }
        actual = actual->suiente;
    }
    cout << endl;
}

void liber(NodoDoble *&cabeza)
{
    NodoDoble *actual = cabeza;
    while (actual != nullptr)
    {
        NodoDoble *temp = actual;
        actual = actual->suiente;
        delete temp;
    }
    cabeza = nullptr;
}

int main()
{
    lista milista;
    milista.insertar(1);
    milista.insertar(2);
    milista.insertar(3);
    milista.insertar(4);
    milista.insertar(5);
    milista.Mostar();

    NodoDoble *cola = nullptr;
    NodoDoble *nueva = nullptr;
    nueva = invertir(milista.obtenercabeaza(), cola);
    imprimir(nueva);
    liber(nueva);
}
