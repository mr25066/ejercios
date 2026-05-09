#include <iostream>
#include <string>
using namespace std;

class Nodo
{

public:
    int codigo;
    string descripcion;
    string Fecha;

    Nodo *siguiente;

    Nodo(int cod, string des, string f)
    {
        codigo = cod;
        descripcion = des;
        Fecha = f;
        siguiente = nullptr;
    };

    void mostrar()
    {
        cout << "Codigo:" << codigo << endl;
        cout << "Descripcion:" << descripcion << endl;
        cout << "Fecha:" << Fecha << endl;
    }
};
class lista
{
private:
    Nodo *cabeza;

    void Insertar(Nodo *&nodo, int id, string d, string f)
    {
        if (nodo == nullptr)
        {
            nodo = new Nodo(id, d, f);
            return;
        }
        else
        {
            Insertar(nodo->siguiente, id, d, f);
        }
    }

    void mostrar(const Nodo *nodo)
    {
        if (nodo == nullptr)
        {

            return;
        }
        else
        {
            cout << "----------------------------------" << endl;
            cout << "Codigo:" << nodo->codigo << endl;
            cout << "Descripcion:" << nodo->descripcion << endl;
            cout << "Fecha:" << nodo->Fecha << endl;
            cout << "----------------------------------" << endl;
            mostrar(nodo->siguiente);
        }
    }

    bool buscarr(const Nodo *nodo, int codb)
    {
        if (nodo == nullptr)
        {

            return false;
        }
        if (nodo->codigo == codb)
        {
            cout << "Codigo:" << nodo->codigo << endl;
            cout << "Descripcion:" << nodo->descripcion << endl;
            cout << "Fecha:" << nodo->Fecha << endl;
            return true;
        }
        else
        {
            return buscarr(nodo->siguiente, codb);
        }
    }

    bool boor(Nodo *&nodo, int cod)
    {
        if (nodo == nullptr)
        {
            return false;
        }
        if (nodo->codigo == cod)
        {
            Nodo *temp = nodo;
            nodo = nodo->siguiente;
            delete temp;
            return true;
        }
        else
        {
            return boor(nodo->siguiente, cod);
        }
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
    lista() : cabeza(nullptr) {};
    ~lista() { liberarRec(cabeza); };
    void inse(int id, string d, string f)
    {
        Insertar(cabeza, id, d, f);
    }

    void mostr()
    {
        cout << "-------------lista-------------" << endl;
        mostrar(cabeza);
    }

    void bus(int id)
    {
        if (!buscarr(cabeza, id))
        {
            cout << "no encontrado" << endl;
        }
    }
    void borrar(int id)
    {
        if (boor(cabeza, id))
        {
            cout << "borrardo correctamente" << endl;
        }
        else
        {
            cout << "No se pudo encontar" << endl;
        }
    }
};

int main()
{
    lista milista;
    int op = 1;
    int id;
    string d, f;
    while (op != 0)
    {
        cout << "1.añadir\n2.mostrar\n3.buscar\n4.borrar" << endl;
        cin >> op;
        switch (op)
        {
        case 1:
            do
            {
                cout << "Escribe el codigo" << endl;
                cin >> id;
            } while (id < 1);
            cout << "Escribe el descripcion" << endl;
            cin >> d;
            cout << "Escribe el fecha" << endl;
            cin >> f;
            milista.inse(id, d, f);
            break;
        case 2:
            milista.mostr();
            break;
        case 3:
            do
            {
                cout << "Escribe el codigo" << endl;
                cin >> id;
            } while (id < 1);
            milista.bus(id);
            break;
        case 4:
              do
            {
                cout << "Escribe el codigo" << endl;
                cin >> id;
            } while (id < 1);
            milista.borrar(id);
            break;

        default:
            break;
        }
    }
    return 0;
}