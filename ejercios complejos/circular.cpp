#include <iostream>
#include <string>

using namespace std;

// --- Clase Nodo Circular (igual que la simple) ---
class NodoCircular {
public:
    int dato;
    NodoCircular* siguiente;

    NodoCircular(int d) : dato(d), siguiente(nullptr) {}
};

// --- Clase Lista Circular (acceso por el último nodo) ---
class ListaCircular {
private:
    NodoCircular* ultimo; // Puntero al último nodo

    // Auxiliar: Obtener el primer nodo (cabeza)
    NodoCircular* obtenerCabeza() const {
        return (ultimo == nullptr) ? nullptr : ultimo->siguiente;
    }

public:
    ListaCircular() : ultimo(nullptr) {}

    // 1. Insertar al Inicio (O(1))
    void insertarInicio(int d) {
        NodoCircular* nuevo = new NodoCircular(d);
        if (ultimo == nullptr) {
            ultimo = nuevo;
            ultimo->siguiente = ultimo; // Se apunta a sí mismo
        } else {
            nuevo->siguiente = ultimo->siguiente; // Nuevo apunta a la cabeza antigua
            ultimo->siguiente = nuevo;           // El último apunta al nuevo
        }
    }

    // 2. Insertar al Final (O(1))
    void insertarFinal(int d) {
        NodoCircular* nuevo = new NodoCircular(d);
        if (ultimo == nullptr) {
            ultimo = nuevo;
            ultimo->siguiente = ultimo;
        } else {
            nuevo->siguiente = ultimo->siguiente; // Nuevo apunta a la cabeza
            ultimo->siguiente = nuevo;           // El antiguo último apunta al nuevo
            ultimo = nuevo;                      // El nuevo es el último
        }
    }

    // 3. Insertar en Medio (por Posición) (O(n))
    void insertarEnMedio(int d, int posicion) {
        if (posicion <= 0) {
            insertarInicio(d);
            return;
        }
        if (ultimo == nullptr) {
            insertarInicio(d);
            return;
        }
        
        NodoCircular* nuevo = new NodoCircular(d);
        NodoCircular* actual = obtenerCabeza();
        NodoCircular* anterior = ultimo; // El anterior a la cabeza es el último
        int contador = 0;

        // Recorrer hasta la posición, sin sobrepasar un ciclo completo
        while (contador < posicion) {
            anterior = actual;
            actual = actual->siguiente;
            
            if (actual == obtenerCabeza() && contador < posicion) {
                 // Si da una vuelta completa antes de llegar a 'posicion', inserta al final.
                 insertarFinal(d);
                 return;
            }
            contador++;
        }
        
        // Insertar 'nuevo' entre 'anterior' y 'actual'
        nuevo->siguiente = actual;
        anterior->siguiente = nuevo;

        // Si se insertó donde estaba el último (pero el último era 'anterior'),
        // no necesitamos actualizar el puntero 'ultimo'.
    }

    // 4. Borrar por Valor (O(n))
    void borrar(int valor) {
        if (ultimo == nullptr) return;

        NodoCircular* actual = obtenerCabeza();
        NodoCircular* anterior = ultimo;
        
        // Iterar hasta que el puntero 'actual' vuelva al inicio
        do {
            if (actual->dato == valor) {
                // Caso 1: Único nodo
                if (actual == ultimo && actual == ultimo->siguiente) {
                    delete actual;
                    ultimo = nullptr;
                    cout << "✅ Borrado el único valor: " << valor << "." << endl;
                    return;
                }
                
                // Caso 2: Múltiples nodos
                anterior->siguiente = actual->siguiente; // Re-enlazar
                
                // Si el nodo borrado era el último, movemos 'ultimo' al anterior
                if (actual == ultimo) {
                    ultimo = anterior;
                }
                
                delete actual;
                cout << "✅ Borrado el valor: " << valor << "." << endl;
                return;
            }
            anterior = actual;
            actual = actual->siguiente;
        } while (actual != obtenerCabeza());

        cout << "❌ Valor " << valor << " no encontrado." << endl;
    }

    // 5. Buscar por Valor (O(n))
    bool buscar(int valor) {
        if (ultimo == nullptr) return false;
        NodoCircular* actual = obtenerCabeza();
        
        do {
            if (actual->dato == valor) {
                return true;
            }
            actual = actual->siguiente;
        } while (actual != obtenerCabeza()); // Parar cuando se complete el ciclo
        
        return false;
    }

    // Mostrar (Auxiliar)
    void mostrar() {
        if (ultimo == nullptr) {
            cout << "Lista vacía." << endl;
            return;
        }
        NodoCircular* actual = obtenerCabeza();
        do {
            cout << actual->dato << " -> ";
            actual = actual->siguiente;
        } while (actual != obtenerCabeza());
        cout << "(vuelve al inicio)" << endl;
    }
};


int main() {
    ListaCircular lista;
    lista.insertarInicio(10);
    lista.insertarFinal(30);
    lista.insertarEnMedio(20, 1); // 10 -> 20 -> 30
    lista.mostrar(); // 10 -> 20 -> 30 -> (vuelve al inicio)
    cout << "Buscar 20: " << (lista.buscar(20) ? "Encontrado" : "No encontrado") << endl;
    lista.borrar(20);
    lista.mostrar(); // 10 -> 30 -> (vuelve al inicio)
    return 0;
}
