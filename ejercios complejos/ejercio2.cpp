#include <iostream>
using namespace std;

// ==========================
// Nodo de lista simple
// ==========================
class NodoSimple {
public:
    int valor;
    NodoSimple* siguiente;

    NodoSimple(int v) {
        valor = v;
        siguiente = nullptr;
    }
};

// ==========================
// Nodo de lista doble
// ==========================
class NodoDoble {
public:
    int valor;
    NodoDoble* siguiente;
    NodoDoble* anterior;

    NodoDoble(int v) {
        valor = v;
        siguiente = nullptr;
        anterior = nullptr;
    }
};

// ==========================
// Lista simplemente enlazada
// ==========================
class ListaSimple {
private:
    NodoSimple* cabeza;

public:
    ListaSimple() {
        cabeza = nullptr;
    }

    void insertarFinal(int v) {
        if (cabeza == nullptr) {
            cabeza = new NodoSimple(v);
            return;
        }
        NodoSimple* actual = cabeza;
        while (actual->siguiente != nullptr)
            actual = actual->siguiente;
        actual->siguiente = new NodoSimple(v);
    }

    void imprimir() {
        NodoSimple* actual = cabeza;
        while (actual != nullptr) {
            cout << actual->valor;
            if (actual->siguiente != nullptr)
                cout << " -> ";
            actual = actual->siguiente;
        }
        cout << endl;
    }

    NodoSimple* obtenerCabeza() {
        return cabeza;
    }
};

// ==========================
// Función recursiva: convierte e invierte
// ==========================
NodoDoble* convertir_invertir(NodoSimple* nodoSimple) {
    if (nodoSimple == nullptr)
        return nullptr;

    // Llegar al final de la lista simple
    if (nodoSimple->siguiente == nullptr) {
        // Último nodo de la simple -> primer nodo de la doble
        return new NodoDoble(nodoSimple->valor);
    }

    // Recursión hacia adelante
    NodoDoble* cabezaDoble = convertir_invertir(nodoSimple->siguiente);

    // Buscar el último nodo de la lista doble actual
    NodoDoble* actual = cabezaDoble;
    while (actual->siguiente != nullptr)
        actual = actual->siguiente;

    // Crear y enlazar el nuevo nodo al final
    NodoDoble* nuevo = new NodoDoble(nodoSimple->valor);
    actual->siguiente = nuevo;
    nuevo->anterior = actual;

    return cabezaDoble;
}

// ==========================
// Imprimir lista doble
// ==========================
void imprimirListaDoble(NodoDoble* cabeza) {
    NodoDoble* actual = cabeza;
    while (actual != nullptr) {
        cout << actual->valor;
        if (actual->siguiente != nullptr)
            cout << " <-> ";
        actual = actual->siguiente;
    }
    cout << endl;
}

// ==========================
// MAIN
// ==========================
int main() {
    ListaSimple lista;
    lista.insertarFinal(1);
    lista.insertarFinal(2);
    lista.insertarFinal(3);
    lista.insertarFinal(4);
    lista.insertarFinal(5);

    cout << "Lista simplemente enlazada:" << endl;
    lista.imprimir();

    NodoDoble* listaDoble = convertir_invertir(lista.obtenerCabeza());

    cout << "\nLista doblemente enlazada invertida:" << endl;
    imprimirListaDoble(listaDoble);

    return 0;
}
