#include <iostream>
#include <string>
using namespace std;

class Nodo {
public:
    int Id;
    string Nombre;
    float Nota;
    Nodo* siguiente;
    Nodo* anterior;

    Nodo(int id, string nombre, float nota) {
        Id = id;
        Nombre = nombre;
        Nota = nota;
        siguiente = nullptr;
        anterior = nullptr;
    }
};

class Lista {
private:
    Nodo* cabeza;

    // ===== Función recursiva para insertar al final =====
    void insertarRecursivo(Nodo* actual, Nodo* nuevo) {
        if (actual->siguiente == cabeza) {
            actual->siguiente = nuevo;
            nuevo->anterior = actual;
            nuevo->siguiente = cabeza;
            cabeza->anterior = nuevo;
            return;
        }
        insertarRecursivo(actual->siguiente, nuevo);
    }

    // ===== Mostrar lista (recursivo circular) =====
    void mostrarRecursivo(Nodo* nodo, Nodo* inicio) {
        if (nodo == nullptr)
            return;
        cout << "ID: " << nodo->Id << "\nNombre: " << nodo->Nombre
             << "\nNota: " << nodo->Nota << "\n---------------------\n";
        if (nodo->siguiente != inicio)
            mostrarRecursivo(nodo->siguiente, inicio);
    }

    // ===== Eliminar por ID =====
    void eliminarRecursivo(Nodo* nodo, int id) {
        if (nodo == nullptr)
            return;

        Nodo* siguiente = nodo->siguiente;
        if (nodo->Id == id) {
            if (nodo == cabeza && cabeza->siguiente == cabeza) {
                delete cabeza;
                cabeza = nullptr;
                return;
            }
            if (nodo == cabeza)
                cabeza = cabeza->siguiente;

            nodo->anterior->siguiente = nodo->siguiente;
            nodo->siguiente->anterior = nodo->anterior;
            delete nodo;
            return;
        }

        if (siguiente != cabeza)
            eliminarRecursivo(siguiente, id);
    }

    // ===== Suma de notas (recursiva circular) =====
    float sumarNotas(Nodo* nodo, Nodo* inicio) {
        if (nodo == nullptr)
            return 0;
        if (nodo->siguiente == inicio)
            return nodo->Nota;
        return nodo->Nota + sumarNotas(nodo->siguiente, inicio);
    }

    // ===== Contar estudiantes (recursiva circular) =====
    int contar(Nodo* nodo, Nodo* inicio) {
        if (nodo == nullptr)
            return 0;
        if (nodo->siguiente == inicio)
            return 1;
        return 1 + contar(nodo->siguiente, inicio);
    }

public:
    Lista() {
        cabeza = nullptr;
    }

    // ===== Insertar al final =====
    void insertar(int id, string nombre, float nota) {
        Nodo* nuevo = new Nodo(id, nombre, nota);
        if (cabeza == nullptr) {
            cabeza = nuevo;
            cabeza->siguiente = cabeza;
            cabeza->anterior = cabeza;
            return;
        }
        insertarRecursivo(cabeza, nuevo);
    }

    // ===== Mostrar todos los estudiantes =====
    void mostrar() {
        if (cabeza == nullptr) {
            cout << "Lista vacía.\n";
            return;
        }
        mostrarRecursivo(cabeza, cabeza);
    }

    // ===== Eliminar estudiante por ID =====
    void eliminar(int id) {
        if (cabeza == nullptr)
            return;
        eliminarRecursivo(cabeza, id);
    }

    // ===== Calcular promedio general =====
    void promedio() {
        if (cabeza == nullptr) {
            cout << "No hay estudiantes.\n";
            return;
        }
        float total = sumarNotas(cabeza, cabeza);
        int cantidad = contar(cabeza, cabeza);
        cout << "Promedio general: " << total / cantidad << endl;
    }
};

// ==============================
// MAIN
// ==============================
int main() {
    Lista estudiantes;

    estudiantes.insertar(1, "Pepe", 8.5);
    estudiantes.insertar(2, "Ana", 10);
    estudiantes.insertar(3, "Luis", 6.9);
    estudiantes.insertar(4, "Sofia", 9.2);
    estudiantes.insertar(5, "Carlos", 7.4);

    cout << "=== Lista circular de estudiantes ===\n";
    estudiantes.mostrar();
    estudiantes.promedio();

    cout << "\n=== Eliminando estudiante con ID 3 ===\n";
    estudiantes.eliminar(3);
    estudiantes.mostrar();
    estudiantes.promedio();

    return 0;
}
