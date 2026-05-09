#include <iostream>
#include <cstdlib> // Para rand() y srand()
#include <ctime>   // Para time()

// -----------------------------------------------------------------------------
// 1. CLASE NODO (Implementación con Template)
// -----------------------------------------------------------------------------
template <typename T>
class Nodo {
public:
    T dato;               // El dato que almacena el nodo (tipo genérico T)
    Nodo<T>* siguiente;   // Puntero al siguiente nodo

    // Constructor para inicializar el nodo
    Nodo(const T& val, Nodo<T>* sig = nullptr) : dato(val), siguiente(sig) {}
};

// -----------------------------------------------------------------------------
// 2. CLASE LISTA (Implementación con Template)
// -----------------------------------------------------------------------------
template <typename T>
class Lista {
private:
    Nodo<T>* cabeza; // Puntero al primer nodo de la lista

public:
    // Constructor: Inicializa la lista como vacía
    Lista() : cabeza(nullptr) {}

    // Destructor: Importante para liberar la memoria de los nodos creados
    ~Lista() {
        Nodo<T>* actual = cabeza;
        while (actual != nullptr) {
            Nodo<T>* siguiente = actual->siguiente;
            delete actual;
            actual = siguiente;
        }
        cabeza = nullptr; // Asegura que la lista esté vacía después de la destrucción
    }

    /**
     * Requisito 2: Inserta un nuevo nodo al inicio (cabeza) de la lista.
     * @param elemento El valor a insertar.
     */
    void insertarCabezaLista(const T& elemento) {
        // 1. Crear el nuevo nodo. Su puntero 'siguiente' apunta a la antigua cabeza.
        Nodo<T>* nuevoNodo = new Nodo<T>(elemento, cabeza);
        
        // 2. Actualizar la 'cabeza' para que apunte al nuevo nodo.
        cabeza = nuevoNodo;
    }

    /**
     * Función auxiliar (similar a 'visualizar()' del texto) para mostrar todos los elementos.
     */
    void visualizar() const {
        Nodo<T>* actual = cabeza;
        std::cout << "Lista completa (orden de inserción inverso): [ ";
        while (actual != nullptr) {
            std::cout << actual->dato << " ";
            actual = actual->siguiente;
        }
        std::cout << "]\n";
    }

    /**
     * Requisito 3: Recorre la lista para mostrar solo los números pares.
     * IMPORTANTE: Esta función asume que T es un tipo numérico (como 'int').
     */
    void mostrarNumerosPares() const {
        Nodo<T>* actual = cabeza;
        bool encontrado = false;
        
        std::cout << "\n--- Números Pares ---\n";
        std::cout << "Pares encontrados: ";
        
        while (actual != nullptr) {
            // Se realiza la comprobación de paridad usando el operador módulo %.
            if (actual->dato % 2 == 0) {
                std::cout << actual->dato << " ";
                encontrado = true;
            }
            actual = actual->siguiente; // Avanza al siguiente nodo
        }
        
        if (!encontrado) {
            std::cout << "No se encontraron números pares.";
        }
        std::cout << std::endl;
    }
};

// -----------------------------------------------------------------------------
// 3. FUNCIÓN PRINCIPAL (main)
// -----------------------------------------------------------------------------
int main() {
    // Inicializar el generador de números aleatorios con la hora actual
    srand(static_cast<unsigned int>(time(0))); 
    
    // Crear el objeto Lista, especificando que almacenará enteros (int)
    // Requisito: Se crea un objeto Lista.
    Lista<int> miLista;
    const int NUM_ELEMENTOS = 15;
    
    std::cout << "--- Inicio del Ejercicio 10.1 ---\n";
    std::cout << "Generando e insertando " << NUM_ELEMENTOS << " números aleatorios:\n";

    // Requisito 1 y 2: Bucle para crear la lista de números aleatorios 
    // e insertarlos iterativamente por la cabeza.
    for (int i = 0; i < NUM_ELEMENTOS; ++i) {
        // Generar número aleatorio entre 1 y 100
        int numAleatorio = 1 + rand() % 100; 
        
        // Insertar por la cabeza
        miLista.insertarCabezaLista(numAleatorio);
        std::cout << " -> Insertado: " << numAleatorio << std::endl;
    }

    // Llamar a visualizar() para mostrar la lista completa
    // (Esta función es la mencionada en el texto del ejercicio).
    miLista.visualizar();

    // Requisito 3: Recorrer la lista para mostrar solo los pares.
    miLista.mostrarNumerosPares();
    
    std::cout << "\n--- Fin del Programa ---\n";

    // El destructor (~Lista) se llama automáticamente aquí para liberar la memoria.
    return 0;
}