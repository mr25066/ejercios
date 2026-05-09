#include <iostream>
using namespace std;

template <typename T>
class Nodo
{ /* data */
public:
    T dato;
    Nodo<T> *siguiente;
    Nodo(const T &val, Nodo<T> *sig = nullptr) : dato(val), siguiente(sig) {}
};

template <typename T>
class lista
{
private:
    Nodo<T> *cabeza;

public:
    lista() : cabeza(nullptr) {}
    ~lista(){
         Nodo<T>* actual = cabeza;
        while (actual != nullptr) {
            Nodo<T>* siguiente = actual->siguiente;
            delete actual;
            actual = siguiente;
        }
        cabeza = nullptr; 
    }

    void insertarencabezo(const T &elemto)
    {
        Nodo<T>* nuevonodo = new Nodo<T>(elemto, cabeza);
        cabeza = nuevonodo;
    }
    void insarfianl(const T &elemento)
    {
        Nodo<T>* nuevonodo = new Nodo<T>(elemento, nullptr);
    
        if (cabeza==nullptr)
        {
            cabeza=nuevonodo;
            return;
        }
        
        Nodo<T>* actual=cabeza;

        while (actual->siguiente!=nullptr)
        {
           actual=actual->siguiente;
        }
        
        actual->siguiente=nuevonodo;
    }
    void visualisar()
    {
        Nodo<T>* actual = cabeza;
        cout << "lista" << endl;
        if (actual==nullptr)
        {
            cout<<"la lista esta vacio"<<endl;
            return ;
        }
        
        while (actual != nullptr)
        {
            cout << actual->dato <<"- NULL"<<endl;
            actual = actual->siguiente;
        }
      
    }
};

int main()
{
    lista<int> milista;
    int op = 1;
      int num;
    while (op != 0)
    {
        cout<<"1.insertar en la cabeza\n2.inseratar en cola\n3.visualiazar"<<endl;
        cin>>op;
        switch (op)
        {
        case 1:
            
            cout<< "Escribe el numero a insertar"<<endl;
            cin>>num;
            milista.insertarencabezo(num);
            break;
        case 2:
            
            cout<< "Escribe el numero a insertar"<<endl;
            cin>>num;
            cin>>op;
            milista.insarfianl(num);
            break;

        case 3:
            milista.visualisar();
            break;
        default:
        cout<<"no hay opcion mas akka de tres";
            break;
        }
    }

    return 0;
}
