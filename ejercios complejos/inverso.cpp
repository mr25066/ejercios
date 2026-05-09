#include <iostream>
#include <string>
using namespace std;

class Nodo
{
public:
    int Id;
    string Name;
    float Nota;
    Nodo *siguiente;
    Nodo *anterior;

    Nodo(int id, string name, float nota)
    {
        Id = id;
        Name = name;
        Nota = nota;
        siguiente = nullptr;
        anterior = nullptr;
    }
};

class lista
{
private:
    Nodo *cabeza;
    Nodo *cola; // nuevo puntero al final de la lista

    // ========== MÉTODOS RECURSIVOS PRIVADOS ==========
    void agregar(Nodo *&nodo, int id, string name, float nota)
    {
        if (nodo == nullptr)
        {
            nodo = new Nodo(id, name, nota);
            cola = nodo; // si era el final, actualizamos cola
            return;
        }
        if (nodo->siguiente == nullptr)
        {
            nodo->siguiente = new Nodo(id, name, nota);
            nodo->siguiente->anterior = nodo;
            cola = nodo->siguiente; // actualizar cola
        }
        else
        {
            agregar(nodo->siguiente, id, name, nota);
        }
    }

    void mostra(Nodo *nodo)
    {
        if (nodo == nullptr)
            return;

        cout << "Id: " << nodo->Id << "\nNombre: " << nodo->Name << "\nNota: " << nodo->Nota << endl;
        cout << "---------------------" << endl;

        mostra(nodo->siguiente);
    }

    void mostrarInversoRec(Nodo *nodo)
    {
        if (nodo == nullptr)
            return;

        cout << "Id: " << nodo->Id << "\nNombre: " << nodo->Name << "\nNota: " << nodo->Nota << endl;
        cout << "---------------------" << endl;

        mostrarInversoRec(nodo->anterior);
    }

    void erase(Nodo *&nodo, int id)
    {
        if (nodo == nullptr)
            return;

        erase(nodo->siguiente, id);

        if (nodo->Id == id)
        {
            Nodo *temp = nodo;
            if (nodo->anterior != nullptr)
                nodo->anterior->siguiente = nodo->siguiente;
            else
                cabeza = nodo->siguiente; // si era cabeza

            if (nodo->siguiente != nullptr)
                nodo->siguiente->anterior = nodo->anterior;
            else
                cola = nodo->anterior; // si era cola

            delete temp;
        }
    }

    float suma(Nodo *nodo)
    {
        if (nodo == nullptr)
            return 0;
        return nodo->Nota + suma(nodo->siguiente);
    }

    int contar(Nodo *nodo)
    {
        if (nodo == nullptr)
            return 0;
        return 1 + contar(nodo->siguiente);
    }

public:
    lista()
    {
        cabeza = nullptr;
        cola = nullptr;
    }

    // ========== MÉTODOS PÚBLICOS ==========
    void insertar(int id, string name, float nota)
    {
        if (cabeza == nullptr)
        {
            cabeza = new Nodo(id, name, nota);
            cola = cabeza;
        }
        else
        {
            agregar(cabeza, id, name, nota);
        }
    }

    void mostrar()
    {
        cout << "\n=== Lista (inicio a fin) ===" << endl;
        mostra(cabeza);
    }

    void mostrarInverso()
    {
        if (cola == nullptr)
        {
            cout << "Lista vacía." << endl;
            return;
        }
        cout << "\n=== Lista invertida (fin a inicio) ===" << endl;
        mostrarInversoRec(cola);
    }

    void borrar(int id)
    {
        erase(cabeza, id);
    }

    void promedio()
    {
        int total = contar(cabeza);
        if (total == 0)
        {
            cout << "No hay estudiantes." << endl;
            return;
        }
        float prom = suma(cabeza) / total;
        cout << "Promedio general: " << prom << endl;
    }
};

// ========== MAIN ==========
int main()
{
    lista milista;
    milista.insertar(1, "Pepe", 9.9);
    milista.insertar(2, "Ana", 10);
    milista.insertar(3, "Chepe", 0);
    milista.insertar(4, "Luis", 5.9);
    milista.insertar(5, "Zeus", 9.9);

    milista.mostrar();
    milista.mostrarInverso();

    milista.promedio();

    cout << "\n--- Eliminando ID 3 ---\n";
    milista.borrar(3);

    milista.mostrar();
    milista.mostrarInverso();
    milista.promedio();

    return 0;
}
