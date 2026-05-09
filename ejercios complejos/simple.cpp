#include <iostream>
#include <string>

using namespace std;

// --- Clase Nodo Simple ---
class Nodo {
public:
    int dato;
    Nodo* siguiente;

    Nodo(int d) : dato(d), siguiente(nullptr) {}
};

// --- Clase Lista Simple ---
class ListaSimple {
private:
    Nodo* cabeza;

public:
    ListaSimple() : cabeza(nullptr) {}

    // 1. Insertar al Inicio (O(1))
    void insertarInicio(int d) {
        Nodo* nuevo = new Nodo(d);
        nuevo->siguiente = cabeza;
        cabeza = nuevo;
    }

    // 2. Insertar al Final (O(n))
    void insertarFinal(int d) {
        Nodo* nuevo = new Nodo(d);
        if (cabeza == nullptr) {
            cabeza = nuevo;
            return;
        }
        Nodo* actual = cabeza;
        while (actual->siguiente != nullptr) {
            actual = actual->siguiente;
        }
        actual->siguiente = nuevo;
    }

    // 3. Insertar en Medio (por Posición) (O(n))
    void insertarEnMedio(int d, int posicion) {
        if (posicion <= 0) {
            insertarInicio(d);
            return;
        }
        Nodo* nuevo = new Nodo(d);
        Nodo* actual = cabeza;
        Nodo* anterior = nullptr;
        int contador = 0;

        while (actual != nullptr && contador < posicion) {
            anterior = actual;
            actual = actual->siguiente;
            contador++;
        }

        if (anterior == nullptr) { // Posición 0 o lista vacía
            cabeza = nuevo;
        } else {
            nuevo->siguiente = actual;
            anterior->siguiente = nuevo;
        }
    }

    // 4. Borrar por Valor (O(n))
    void borrar(int valor) {
        Nodo* actual = cabeza;
        Nodo* anterior = nullptr;

        // Caso 1: Borrar la cabeza
        if (actual != nullptr && actual->dato == valor) {
            cabeza = actual->siguiente;
            delete actual;
            cout << "✅ Borrado el valor: " << valor << " del inicio." << endl;
            return;
        }

        // Caso 2: Buscar en el resto de la lista
        while (actual != nullptr && actual->dato != valor) {
            anterior = actual;
            actual = actual->siguiente;
        }

        if (actual == nullptr) {
            cout << "❌ Valor " << valor << " no encontrado." << endl;
            return;
        }

        // Caso 3: Borrar nodo intermedio/final
        anterior->siguiente = actual->siguiente;
        delete actual;
        cout << "✅ Borrado el valor: " << valor << "." << endl;
    }

    // 5. Buscar por Valor (O(n))
    bool buscar(int valor) {
        Nodo* actual = cabeza;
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
        Nodo* actual = cabeza;
        if (actual == nullptr) {
            cout << "Lista vacía." << endl;
            return;
        }
        while (actual != nullptr) {
            cout << actual->dato << " -> ";
            actual = actual->siguiente;
        }
        cout << "NULL" << endl;
    }
};

int main() {
    ListaSimple lista;
    lista.insertarInicio(10);
    lista.insertarFinal(30);
    lista.insertarEnMedio(20, 1); // 10 -> 20 -> 30
    lista.mostrar(); // 10 -> 20 -> 30 -> NULL
    cout << "Buscar 20: " << (lista.buscar(20) ? "Encontrado" : "No encontrado") << endl;
    lista.borrar(20);
    lista.mostrar(); // 10 -> 30 -> NULL
    return 0;
}
