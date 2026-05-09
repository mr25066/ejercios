#include <iostream>
#include <string>
#include <iomanip>
#include <utility> // Se mantiene para usar 'pair' internamente en algunas clases si fuera necesario, pero no en el promedio.

using namespace std;

// ======================================================================
// 1. DEFINICIÓN DE ESTRUCTURAS
// ======================================================================

struct Estudiante {
    int id;
    string nombre;
    float notaFinal;

    void mostrar() const {
        cout << "  [ID: " << id << " | Nombre: " << nombre 
             << " | Nota: " << fixed << setprecision(1) << notaFinal << "]" << endl;
    }
};

class NodoRegistro {
public:
    Estudiante datos;
    NodoRegistro *siguiente;

    NodoRegistro(const Estudiante& est) : datos(est), siguiente(nullptr) {}
};

// ======================================================================
// 2. FUNCIONES GLOBALES RECURSIVAS (Todas en VOID o con retorno de puntero)
// ======================================================================

// 1. INSERTAR AL FINAL (Recursiva, VOID con referencia)
void insertarRec(NodoRegistro*& actual, const Estudiante& nuevo) {
    if (actual == nullptr) {
        actual = new NodoRegistro(nuevo);
        return;
    }
    insertarRec(actual->siguiente, nuevo);
}

// 2. MOSTRAR LA LISTA (Recursiva, VOID)
void mostrarRec(const NodoRegistro* actual) {
    if (actual == nullptr) return; 
    actual->datos.mostrar();
    mostrarRec(actual->siguiente);
}

// 3. CALCULAR SUMA Y CUENTA (Recursiva, VOID con referencias)
void calcularSumaCuentaRec(const NodoRegistro* actual, float& suma, int& contador) {
    if (actual == nullptr) {
        return; // Caso Base
    }
    
    // Paso Recursivo: Actualizar los contadores que están en la pila principal (main)
    suma += actual->datos.notaFinal;
    contador++;
    
    // Llamada recursiva
    calcularSumaCuentaRec(actual->siguiente, suma, contador);
}

// 4. ELIMINAR POR ID (Recursiva, mantiene retorno para actualizar la estructura de la lista)
NodoRegistro* eliminarRec(NodoRegistro* actual, int id_eliminar) {
    if (actual == nullptr) return nullptr;

    if (actual->datos.id == id_eliminar) {
        NodoRegistro* nodoSiguiente = actual->siguiente;
        delete actual;
        return nodoSiguiente;
    }
    actual->siguiente = eliminarRec(actual->siguiente, id_eliminar);
    return actual;
}

// 5. BUSCAR POR ID (Recursiva, se mantiene con retorno para devolver el objeto encontrado)
const Estudiante* buscarRec(const NodoRegistro* actual, int id_buscado) {
    if (actual == nullptr) return nullptr;
    if (actual->datos.id == id_buscado) return &(actual->datos);
    return buscarRec(actual->siguiente, id_buscado);
}

// 6. FILTRAR APROBADOS (Recursiva, VOID) - Declaración adelantada
void filtrar_Aprobados(NodoRegistro* actual_origen, ListaRegistro* lista_destino, float nota_minima); 


// ======================================================================
// 3. CLASE CONTENEDORA (Llama a las funciones globales)
// ======================================================================

class ListaRegistro {
private:
    NodoRegistro *cabeza;
    
public:
    ListaRegistro() : cabeza(nullptr) {}
    ~ListaRegistro() { 
        // Destructor iterativo simple
        NodoRegistro *temp = cabeza;
        while(temp != nullptr) {
            NodoRegistro *siguiente = temp->siguiente;
            delete temp;
            temp = siguiente;
        }
        cabeza = nullptr;
    }
    
    NodoRegistro* getCabeza() const { return cabeza; }

    // Método que llama a la función void
    void insertarEstudiante(const Estudiante& est) {
        insertarRec(cabeza, est);
    }
    
    void mostrarEstudiantes() const {
        if (cabeza == nullptr) {
            cout << "  (La lista de registro esta vacia)" << endl;
            return;
        }
        mostrarRec(cabeza);
    }
    
    void eliminarEstudiante(int id) {
        cabeza = eliminarRec(cabeza, id);
    }
    
    void buscarEstudiante(int id) const {
        const Estudiante* encontrado = buscarRec(cabeza, id);
        if (encontrado) {
            cout << "\n -> Estudiante ID " << id << " encontrado: ";
            encontrado->mostrar();
        } else {
            cout << "\n -> Estudiante ID " << id << " no encontrado." << endl;
        }
    }
    
    // MÉTODO ACTUALIZADO: Llama a la función void y calcula el promedio
    float calcularPromedio() const {
        float sumaTotal = 0.0f;
        int contadorTotal = 0;
        
        // Llama a la función auxiliar, pasando los contadores por REFERENCIA
        calcularSumaCuentaRec(cabeza, sumaTotal, contadorTotal);
        
        if (contadorTotal == 0) return 0.0f;
        
        return sumaTotal / contadorTotal;
    }
};

// 6. FILTRAR APROBADOS (Recursiva, VOID) - Implementación
void filtrar_Aprobados(NodoRegistro* actual_origen, ListaRegistro* lista_destino, float nota_minima) {
    if (actual_origen == nullptr) {
        return; 
    }

    if (actual_origen->datos.notaFinal >= nota_minima) {
        lista_destino->insertarEstudiante(actual_origen->datos);
    }

    filtrar_Aprobados(actual_origen->siguiente, lista_destino, nota_minima);
}


// ======================================================================
// MAIN: DEMOSTRACIÓN DEL PROGRAMA
// ======================================================================
int main() {
    cout << fixed << setprecision(2);
    
    ListaRegistro listaOriginal;
    
    cout << "--- 1. INSERCIÓN DE ESTUDIANTES (RECURSIVA VOID) ---\n";
    listaOriginal.insertarEstudiante({101, "Alice", 8.5f});
    listaOriginal.insertarEstudiante({102, "Bob", 5.9f});
    listaOriginal.insertarEstudiante({103, "Charlie", 7.0f});
    listaOriginal.insertarEstudiante({104, "David", 4.5f});
    listaOriginal.insertarEstudiante({105, "Eve", 9.2f});
    
    cout << "\n--- 2. LISTA ORIGINAL COMPLETA (RECURSIVA VOID) ---\n";
    listaOriginal.mostrarEstudiantes();

    // --- Calcular el promedio general (Recursiva VOID) ---
    float promedio = listaOriginal.calcularPromedio();
    cout << "\n--- 3. PROMEDIO GENERAL (RECURSIVO VOID) ---\n";
    cout << " -> El promedio general de notas es: " << promedio << endl;

    // --- DEMOSTRACIÓN DEL FILTRADO RECURSIVO (VOID) ---
    ListaRegistro listaAprobados;
    float NOTA_MINIMA = 6.0f;
    
    cout << "\n============================================================\n";
    cout << "--- 4. FILTRADO RECURSIVO DE APROBADOS (VOID) ---\n";

    filtrar_Aprobados(listaOriginal.getCabeza(), &listaAprobados, NOTA_MINIMA);
    
    cout << "\n--- LISTA DE ESTUDIANTES APROBADOS (VOID) ---\n";
    listaAprobados.mostrarEstudiantes();
    
    cout << "\n--- FIN DEL PROGRAMA ---\n";

    return 0;
}