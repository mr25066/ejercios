#include <iostream>
#include <string>

using namespace std;

// --- Clase Nodo Doble ---
class NodoDoble {
public:
    int dato;
    NodoDoble* siguiente;
    NodoDoble* anterior;

    NodoDoble(int d) : dato(d), siguiente(nullptr), anterior(nullptr) {}
};

// --- Clase Lista Doble ---
class ListaDoble {
private:
    NodoDoble* cabeza;
    NodoDoble* cola;

public:
    ListaDoble() : cabeza(nullptr), cola(nullptr) {}

    // 1. Insertar al Inicio (O(1))
    void insertarInicio(int d) {
        NodoDoble* nuevo = new NodoDoble(d);
        if (cabeza == nullptr) {
            cabeza = nuevo;
            cola = nuevo;
        } else {
            nuevo->siguiente = cabeza;
            cabeza->anterior = nuevo;
            cabeza = nuevo;
        }
    }

    // 2. Insertar al Final (O(1))
    void insertarFinal(int d) {
        NodoDoble* nuevo = new NodoDoble(d);
        if (cola == nullptr) {
            cabeza = nuevo;
            cola = nuevo;
        } else {
            nuevo->anterior = cola;
            cola->siguiente = nuevo;
            cola = nuevo;
        }
    }

    // 3. Insertar en Medio (por Posición) (O(n))
    void insertarEnMedio(int d, int posicion) {
        if (posicion <= 0) {
            insertarInicio(d);
            return;
        }
        NodoDoble* nuevo = new NodoDoble(d);
        NodoDoble* actual = cabeza;
        int contador = 0;

        while (actual != nullptr && contador < posicion) {
            actual = actual->siguiente;
            contador++;
        }
        
        if (actual == nullptr) {
            insertarFinal(d); // Inserta al final si la posición es muy grande
        } else {
            // Inserta 'nuevo' antes de 'actual'
            nuevo->anterior = actual->anterior;
            nuevo->siguiente = actual;
            actual->anterior->siguiente = nuevo;
            actual->anterior = nuevo;
        }
    }

    // 4. Borrar por Valor (O(n))
    void borrar(int valor) {
        NodoDoble* actual = cabeza;

        while (actual != nullptr && actual->dato != valor) {
            actual = actual->siguiente;
        }

        if (actual == nullptr) {
            cout << "❌ Valor " << valor << " no encontrado." << endl;
            return;
        }

        // 1. Manejar el nodo anterior
        if (actual->anterior != nullptr) {
            actual->anterior->siguiente = actual->siguiente;
        } else {
            cabeza = actual->siguiente; // Era la cabeza
        }

        // 2. Manejar el nodo siguiente
        if (actual->siguiente != nullptr) {
            actual->siguiente->anterior = actual->anterior;
        } else {
            cola = actual->anterior; // Era la cola
        }

        delete actual;
        cout << "✅ Borrado el valor: " << valor << "." << endl;
    }

    // 5. Buscar por Valor (O(n))
    bool buscar(int valor) {
        NodoDoble* actual = cabeza;
        while (actual != nullptr) {
            if (actual->dato == valor) {
                return true;
            }
            actual = actual->siguiente;
        }
        return false;
    }

    // Mostrar (Auxiliar)
    void mostrar() {
        NodoDoble* actual = cabeza;
        if (actual == nullptr) {
            cout << "Lista vacía." << endl;
            return;
        }
        while (actual != nullptr) {
            cout << actual->dato << " <-> ";
            actual = actual->siguiente;
        }
        cout << "NULL" << endl;
    }
};


int main() {
    ListaDoble lista;
    lista.insertarInicio(10);
    lista.insertarFinal(40);
    lista.insertarEnMedio(20, 1); 
    lista.insertarEnMedio(30, 2); // 10 <-> 20 <-> 30 <-> 40
    lista.mostrar(); 
    cout << "Buscar 30: " << (lista.buscar(30) ? "Encontrado" : "No encontrado") << endl;
    lista.borrar(20);
    lista.mostrar(); // 10 <-> 30 <-> 40 <-> NULL
    return 0;
}
