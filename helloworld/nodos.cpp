#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class Nodo
{
public:
    int Id;
    string Nombre;
    float Notaf;
    Nodo *siguiente;

    Nodo(int id, string nombre, float nota)
    {
        Id = id;
        Nombre = nombre;
        Notaf = nota;
        siguiente = nullptr;
    }
    void mostrar()
    {
        cout << "Id:" << Id << ", Nombre:" << Nombre << ", Nota:" << fixed << setprecision(2) << Notaf << endl;
    }
};

class Lista
{
private:
    Nodo *cabeza;
    void insertarrec(Nodo *&nodo, int id, string nombre, float nota)
    {
        if (nodo == nullptr)
        {
            nodo = new Nodo(id, nombre, nota);
        }
        else
        {
            insertarrec(nodo->siguiente, id, nombre, nota);
        }
    }

    void mostrarrec(const Nodo *nodo)
    {
        if (nodo == nullptr)
        {
            return;
        }
        cout << "Id:" << Id << ", Nombre:" << Nombre << ", Nota:" << fixed << setprecision(2) << Notaf << " |" << endl;
        mostrarrec(nodo)
    }
    const Nodo *buscarrec(const Nodo *nodo, int id_buscado) const
    {
        if (nodo == nullptr)
        {
            return nullptr;
        }
        if (nodo->ID == id_buscado)
        {
            return nodo;
        }
        return buscarRec(nodo->siguiente, id_buscado);
    }
    void eliminarRec(Nodo *&nodo, int id_eliminar)
    {
        if (nodo == nullptr)
        {
            return;
        }

        if (nodo->ID == id_eliminar)
        {
            Nodo *temp = nodo;
            nodo = nodo->siguiente;
            delete temp;
        }
        else
        {
            eliminarRec(nodo->siguiente, id_eliminar);
        }
    }
    pair<float, int> calcularSumaYCuentaRec(const Nodo *nodo) const
    {
        if (nodo == nullptr)
        {
            return {0.0f, 0};
        }

        pair<float, int> resultado_resto = calcularSumaYCuentaRec(nodo->siguiente);

        float suma_total = nodo->NotaFinal + resultado_resto.first;
        int cuenta_total = 1 + resultado_resto.second;

        return {suma_total, cuenta_total};
    }
    void liberarRec(Nodo *&nodo)
    {
        if (nodo == nullptr)
            return;
        liberarRec(nodo->siguiente);
        delete nodo;
        nodo = nullptr;
    }

public:
    Lista() : cabeza(nullptr) {}
    ~Lista() { liberarRec(cabeza); }
    void insertar(int id, string nombre, float nota)
    {
        insertarRec(cabeza, id, nombre, nota);
    }
    void mostrar()
    {
        cout << "Lista de Estudiantes" << endl;
        mostrarRec(cabeza);
        cout << "----------------------------" << endl;
    }
    void mostrarRec(const Nodo *nodo)
    {
        if (nodo == nullptr)
        {
            return;
        }
        cout << "| Id: " << nodo->ID << " | Nombre: " << nodo->Nombre << " | Nota: " << fixed << setprecision(2) << nodo->Notaf << " |" << endl;
        mostrarRec(nodo->siguiente);
    }
    void buscar(int id_buscado) const
    {
        const Nodo *encontrado = buscarRec(cabeza, id_buscado);
        cout << "\n Resultado de Búsqueda (Id: " << id_buscado << ") ---" << endl;
        if (encontrado)
        {
            cout << "Estudiante encontrado";
            encontrado->mostrarDatos();
        }
        else
        {
            cout << "Estudiante con Id " << id_buscado << " no encontrado." << endl;
        }
        cout << "------------------------------------------" << endl;
    }
    void eliminar(int id_eliminar)
    {
        cout << "\nEliminando Estudiante (Id: " << id_eliminar << ") ---" << endl;
        Nodo *cabeza_antes = cabeza;
        eliminarRec(cabeza, id_eliminar);

        if (cabeza_antes != cabeza || buscarRec(cabeza_antes, id_eliminar) == nullptr)
        {
            cout << "Eliminación completa o Id no encontrado." << endl;
        }
        else
        {
            cout << "Id no encontrado para eliminar." << endl;
        }
        cout << "------------------------------------------" << endl;
    }
    void calcularPromedioGeneral() const
    {
        pair<float, int> resultado = calcularSumaYCuentaRec(cabeza);
        float suma = resultado.first;
        int cuenta = resultado.second;

        cout << "\n--- Cálculo de Promedio General ---" << endl;
        if (cuenta == 0)
        {
            cout << "La lista está vacía. Promedio: 0.00" << endl;
        }
        else
        {
            float promedio = suma / cuenta;
            cout << "Suma total de notas: " << fixed << setprecision(2) << suma << endl;
            cout << "Total de estudiantes: " << cuenta << endl;
            cout << "Promedio General: " << fixed << setprecision(2) << promedio << endl;
        }
        cout << "-----------------------------------" << endl;
    }
};
int main() {
    Lista curso;

    cout << "INICIO" << endl;


    curso.insertar(101, "Ana Garcia", 8.5f);
    curso.insertar(102, "Luis Perez", 6.0f);
    curso.insertar(103, "Sofia Gomez", 9.8f);
    curso.insertar(104, "Marco Diaz", 7.2f);
    
    cout << "\n-> 4 Estudiantes insertados." << endl;

    
    curso.mostrar();

 
    curso.buscar(103);
    curso.buscar(999); 

    
    curso.calcularPromedioGeneral();

   
    curso.eliminar(102);
    
    
    curso.mostrar();

  
    curso.calcularPromedioGeneral();

    cout << "\nFIN" << endl;
    
    return 0;
}