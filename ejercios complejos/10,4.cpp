#include <iostream>

// -----------------------------------------------------------------------------
// CLASE NODO (Reutilizada del Ejercicio 10.1)
// -----------------------------------------------------------------------------
template <typename T>
class Nodo {
public:
    T dato;
    Nodo<T>* siguiente;

    Nodo(const T& val, Nodo<T>* sig = nullptr) : dato(val), siguiente(sig) {}
};

// -----------------------------------------------------------------------------
// CLASE LISTA (Con la nueva función buscarPorPosicion)
// -----------------------------------------------------------------------------
template <typename T>
class Lista {
private:
    Nodo<T>* cabeza; // Puntero al primer nodo

public:
    Lista() : cabeza(nullptr) {}

    // Función de utilidad para agregar nodos (insertar por la cabeza)
    void insertarCabezaLista(const T& elemento) {
        cabeza = new Nodo<T>(elemento, cabeza);
    }

    

    /**
     * FUNCIÓN DEL EJEMPLO 10.4: Búsqueda de un nodo por su posición.
     * * @param posicion La posición a buscar (se considera 1 para la cabeza).
     * @return Puntero al nodo en esa posición, o nullptr si la posición no existe.
     */
    Nodo<T>* buscarPorPosicion(int posicion) const {
        // Validación inicial: La posición debe ser al menos 1.
        if (posicion < 1) {
            return nullptr;
        }

        // Puntero auxiliar 'indice' que comienza en la cabeza de la lista.
        Nodo<T>* indice = cabeza;
        
        // Un contador 'contadorPos' que rastrea la posición actual, empezando en 1.
        int contadorPos = 1;

        // Bucle de recorrido: Se ejecuta mientras haya nodos disponibles.
        // El bucle también podría escribirse como: while (indice != nullptr && contadorPos < posicion)
        while (indice != nullptr) {
            
            // 1. Condición de éxito: ¿Es la posición deseada?
            if (contadorPos == posicion) {
                // Se encontró el nodo en la posición solicitada.
                return indice;
            }

            // 2. Avanzar al siguiente nodo
            indice = indice->siguiente;
            
            // 3. Incrementar el contador de posición
            contadorPos++;
        }

        // Si el bucle termina, significa que 'indice' llegó a nullptr antes 
        // de encontrar la posición solicitada (es decir, la posición es mayor 
        // que el tamaño de la lista).
        return nullptr;
    }
    
    // ... Otras funciones y destructor ...
};

// -----------------------------------------------------------------------------
// FUNCIÓN PRINCIPAL (main) - Para demostración
// -----------------------------------------------------------------------------
int main() {
    Lista<int> miLista;
    
    // Insertamos 4 nodos (por la cabeza, así que el orden final es: 40, 30, 20, 10)
    miLista.insertarCabezaLista(10); // Posición 4
    miLista.insertarCabezaLista(20); // Posición 3
    miLista.insertarCabezaLista(30); // Posición 2
    miLista.insertarCabezaLista(40); // Posición 1 (la cabeza)

    std::cout << "Lista actual: [40 (Pos 1) -> 30 (Pos 2) -> 20 (Pos 3) -> 10 (Pos 4)]\n\n";

    // --- Prueba de Búsqueda ---
    int pos_a_buscar = 2;
    Nodo<int>* nodoEncontrado = miLista.buscarPorPosicion(pos_a_buscar);

    if (nodoEncontrado != nullptr) {
        std::cout << "Búsqueda en posición " << pos_a_buscar << ": ÉXITO\n";
        std::cout << "Nodo encontrado: " << nodoEncontrado->dato << "\n"; // Debería ser 20
    } else {
        std::cout << "Búsqueda en posición " << pos_a_buscar << ": FALLO\n";
    }
    
    std::cout << "-----------------------------------------\n";

    // --- Prueba de Caso Límite ---
    int pos_fuera_de_rango = 5;
    nodoEncontrado = miLista.buscarPorPosicion(pos_fuera_de_rango);

    if (nodoEncontrado != nullptr) {
        std::cout << "Búsqueda en posición " << pos_fuera_de_rango << ": ÉXITO\n";
        std::cout << "Nodo encontrado: " << nodoEncontrado->dato << "\n";
    } else {
        std::cout << "Búsqueda en posición " << pos_fuera_de_rango << ": FALLO (Posición fuera de rango)\n";
    }

    return 0;
}