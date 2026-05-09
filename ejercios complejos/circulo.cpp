#include <iostream>
using namespace std;

// --- Clase Nodo (sin cambios en la estructura interna) ---
class Nodo
{
public:
    int Num; // Coeficiente
    int X;   // Exponente
    Nodo *siguiente;

    Nodo(int num, int x)
    {
        Num = num;
        X = x;
        siguiente = nullptr;
    };
};

// --- Clase Lista Circular ---
class Lista
{
private:
    // La referencia de acceso es el último nodo, que apunta al primero.
    Nodo *ultimo; 

    // Función auxiliar recursiva para INSERCIÓN (al final)
    void Insertar(Nodo *&nodo, int num, int x)
    {
        // NOTA: La inserción recursiva es compleja en listas circulares
        // ya que el 'nullptr' de parada no existe.
        // Usaremos una inserción iterativa más clara para listas circulares.
        // La lógica de inserción se moverá completamente a la función pública.
    }

public:
    // Constructor: Inicializa 'ultimo' a nullptr
    Lista() : ultimo(nullptr) {};
    
    // Destructor para liberar memoria y evitar fugas
    ~Lista() {
        if (ultimo == nullptr) return;

        Nodo* actual = ultimo->siguiente; // Empieza por el primer nodo
        Nodo* cabeza = ultimo->siguiente;
        
        while (actual != ultimo) {
            Nodo* temp = actual;
            actual = actual->siguiente;
            delete temp;
        }
        // Borrar el último nodo
        delete ultimo;
        ultimo = nullptr;
    }

    // Tarea: Insertar al final (el nuevo nodo será el nuevo 'ultimo')
    void insertar(int num, int x)
    {
        Nodo *nuevo = new Nodo(num, x);

        if (ultimo == nullptr)
        {
            // Caso 1: Lista vacía. El nuevo nodo es el único y se apunta a sí mismo.
            nuevo->siguiente = nuevo;
            ultimo = nuevo;
        }
        else
        {
            // Caso 2: Lista no vacía.
            // 1. El nuevo nodo apunta al que era la cabeza (el siguiente de 'ultimo').
            nuevo->siguiente = ultimo->siguiente; 
            // 2. El nodo que era el último, ahora apunta al nuevo nodo.
            ultimo->siguiente = nuevo;             
            // 3. El nuevo nodo se convierte en el 'ultimo'.
            ultimo = nuevo;                        
        }
    }

    // Tarea: Mostrar la lista
    void mostrar()
    {
        if (ultimo == nullptr)
        {
            cout << "La lista circular está vacía." << endl;
            return;
        }

        // La cabeza es el siguiente del 'ultimo'
        Nodo *actual = ultimo->siguiente; 
        
        cout << "INICIO --> ";
        
        // Recorremos hasta que volvemos al 'ultimo->siguiente' (la cabeza)
        do
        {
            cout << actual->Num << "." << actual->X << " -- ";
            actual = actual->siguiente;
        } while (actual != ultimo->siguiente); // La condición de parada es el inicio

        cout << "FIN (Vuelve al inicio)" << endl;
    }
    
    // Función de ejemplo para obtener el exponente del primer término
    int obtenerExponentePrimerTermino() const {
        if (ultimo == nullptr) return -1;
        // El primer término es el siguiente del último
        return ultimo->siguiente->X;
    }
};

// --- Función Principal ---
int main()
{
    Lista polinomio;
    
    cout << "Creando polinomio: 3x^4 - 4x^2 + 11" << endl;
    
    // El primer nodo insertado se convierte en el inicio (cabeza)
    polinomio.insertar(3, 4);  // 3x^4
    polinomio.insertar(-4, 2); // -4x^2
    polinomio.insertar(11, 0); // 11

    cout << "\n--- Polinomio en Lista Circular (Acceso por último nodo) ---" << endl;
    polinomio.mostrar();
    
    // Verificación de la estructura circular:
    cout << "\nExponente del primer término (3x^4): " << polinomio.obtenerExponentePrimerTermino() << endl;
    
    // Añadimos un término que será el nuevo último nodo
    polinomio.insertar(5, 1); // +5x
    cout << "\nLista después de insertar 5x:" << endl;
    polinomio.mostrar();

    return 0;
}