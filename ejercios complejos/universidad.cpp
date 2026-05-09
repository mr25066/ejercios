#include <iostream>
#include <string>
#include <iomanip> // Para formato de flotantes (notas)
#include <cstdlib> // Para NULL en C, o usar nullptr

using namespace std;

// 1. Estructura de datos del Estudiante
struct Estudiante {
    int ID;
    string nombre;
    float notaFinal;
};

// 2. Clase Nodo (Contiene el registro del estudiante)
class Nodo {
public:
    Estudiante registro;
    Nodo* siguiente;

    // Constructor
    Nodo(Estudiante e) : registro(e), siguiente(nullptr) {}
};
// 3. Clase Lista (Gestión de la lista)
class Lista {
private:
    Nodo* cabeza;

    /* Funciones Auxiliares Recursivas */

    // 1. Inserción al Final Recursiva (Implementa el requisito 1)
    Nodo* _insertarFinalRecursivo(Nodo* actual, Estudiante e) {
        // Caso Base: Si el nodo actual es nullptr (el final de la lista)
        if (actual == nullptr) {
            // Creamos un nuevo nodo y lo devolvemos, terminando la recursión
            return new Nodo(e);
        }
        // Paso Recursivo: Llama a la función con el siguiente nodo
        // y asigna el resultado (el nodo actual o el nuevo nodo) al puntero 'siguiente'.
        actual->siguiente = _insertarFinalRecursivo(actual->siguiente, e);
        return actual;
    }

    // 2. Mostrar Recursivo (Implementa el requisito 2)
    void _mostrarRecursivo(Nodo* actual) {
        // Caso Base: Si el nodo actual es nullptr, la lista termina
        if (actual == nullptr) {
            return;
        }
        // Acción: Muestra los datos del estudiante
        cout << "ID: " << actual->registro.ID
             << " | Nombre: " << actual->registro.nombre
             << " | Nota: " << fixed << setprecision(2) << actual->registro.notaFinal << endl;
        
        // Paso Recursivo: Llama a la función con el siguiente nodo
        _mostrarRecursivo(actual->siguiente);
    }

    // 3. Búsqueda por ID Recursiva (Implementa el requisito 3)
    Nodo* _buscarIDRecursivo(Nodo* actual, int idBuscado) {
        // Caso Base 1: Si el nodo actual es nullptr, no se encontró
        if (actual == nullptr) {
            return nullptr;
        }
        // Caso Base 2: Si se encuentra la ID
        if (actual->registro.ID == idBuscado) {
            return actual;
        }
        // Paso Recursivo: Llama a la función con el siguiente nodo
        return _buscarIDRecursivo(actual->siguiente, idBuscado);
    }

    // 4. Eliminación por ID Recursiva (Implementa el requisito 4)
    Nodo* _eliminarIDRecursivo(Nodo* actual, int idBuscado) {
        // Caso Base 1: Si la lista está vacía o se llegó al final sin encontrar
        if (actual == nullptr) {
            cout << "Estudiante con ID " << idBuscado << " no encontrado para eliminacion.\n";
            return nullptr;
        }

        // Caso Base 2: El nodo actual es el que se quiere eliminar
        if (actual->registro.ID == idBuscado) {
            Nodo* siguienteNodo = actual->siguiente; // Guardamos el enlace
            delete actual; // Liberamos la memoria del nodo actual
            cout << "Estudiante con ID " << idBuscado << " eliminado correctamente.\n";
            return siguienteNodo; // Devolvemos el enlace del nodo siguiente (reconexión)
        }

        // Paso Recursivo: Llama a la función con el siguiente nodo
        // El resultado de la llamada (el enlace reconectado) se asigna a 'siguiente'.
        actual->siguiente = _eliminarIDRecursivo(actual->siguiente, idBuscado);
        return actual;
    }

    // 5. Promedio Recursivo (Implementa el requisito 5)
    float _calcularPromedioRecursivo(Nodo* actual, float& suma, int& contador) {
        // Caso Base: Si el nodo actual es nullptr, termina la recursión
        if (actual == nullptr) {
            if (contador == 0) return 0.0f;
            return suma / contador;
        }
        
        // Acción: Suma la nota y cuenta el estudiante
        suma += actual->registro.notaFinal;
        contador++;

        // Paso Recursivo: Continúa el recorrido. 
        // Devuelve el resultado de la llamada final (el promedio)
        return _calcularPromedioRecursivo(actual->siguiente, suma, contador);
    }

public:
    Lista() : cabeza(nullptr) {}
    
    // Destructor para liberar toda la memoria (no recursivo, pero necesario)
    ~Lista() {
        Nodo* actual = cabeza;
        while (actual != nullptr) {
            Nodo* siguiente = actual->siguiente;
            delete actual;
            actual = siguiente;
        }
        cabeza = nullptr;
    }

    // Funciones Públicas que inician la recursión

    void insertarFinal(Estudiante e) {
        cabeza = _insertarFinalRecursivo(cabeza, e);
    }

    void mostrarEstudiantes() {
        if (cabeza == nullptr) {
            cout << "\nLa lista de estudiantes esta vacia.\n";
            return;
        }
        cout << "\n--- REGISTROS DE ESTUDIANTES (RECURSIVO) ---\n";
        _mostrarRecursivo(cabeza);
    }

    void buscarEstudiante(int idBuscado) {
        cout << "\n--- BUSQUEDA DE ESTUDIANTE (RECURSIVO) ---\n";
        Nodo* encontrado = _buscarIDRecursivo(cabeza, idBuscado);
        if (encontrado) {
            cout << "¡Estudiante encontrado!\n";
            cout << "ID: " << encontrado->registro.ID
                 << " | Nombre: " << encontrado->registro.nombre
                 << " | Nota: " << fixed << setprecision(2) << encontrado->registro.notaFinal << endl;
        } else {
            cout << "Estudiante con ID " << idBuscado << " no encontrado.\n";
        }
    }

    void eliminarEstudiante(int idBuscado) {
        cout << "\n--- ELIMINACION DE ESTUDIANTE (RECURSIVO) ---\n";
        cabeza = _eliminarIDRecursivo(cabeza, idBuscado);
    }

    void calcularPromedio() {
        cout << "\n--- PROMEDIO GENERAL (RECURSIVO) ---\n";
        float suma = 0.0f;
        int contador = 0;
        float promedio = _calcularPromedioRecursivo(cabeza, suma, contador);
        
        if (contador > 0) {
            cout << "Total de estudiantes evaluados: " << contador << endl;
            cout << "Promedio general de notas: " << fixed << setprecision(2) << promedio << endl;
        } else {
            cout << "No hay estudiantes para calcular el promedio.\n";
        }
    }
};
int main() {
    Lista miCurso;
    
    cout << "INICIANDO PROGRAMA DE GESTION DE CALIFICACIONES\n";
    cout << "===============================================\n";

    // 1. Inserción de al menos 3 estudiantes
    miCurso.insertarFinal({101, "Ana Garcia", 8.5f});
    miCurso.insertarFinal({102, "Luis Perez", 6.8f});
    miCurso.insertarFinal({103, "Marta Ruiz", 9.2f});
    miCurso.insertarFinal({104, "Javier Soto", 7.0f});
    miCurso.insertarFinal()

    // 2. Mostrar la lista
    miCurso.mostrarEstudiantes();

    // 3. Buscar un estudiante por ID
    miCurso.buscarEstudiante(102);

    // 4. Mostrar el promedio general
    miCurso.calcularPromedio();

    // 5. Eliminar a un estudiante
    miCurso.eliminarEstudiante(103);
    
    // Verificamos la eliminación
    miCurso.mostrarEstudiantes();

    // Recalculamos el promedio después de la eliminación
    miCurso.calcularPromedio();

    cout << "\nFIN DEL PROGRAMA.\n";

    return 0;
}