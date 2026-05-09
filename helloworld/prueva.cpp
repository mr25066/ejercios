#include <iostream>
#include <vector>
#include <conio.h>

using namespace std;

// Función para verificar si un número es primo.
bool esPrimo(int numero) {
    if (numero <= 1) {
        return false;
    }
    for (int i = 2; i * i <= numero; i++) {
        if (numero % i == 0) {
            return false;
        }
    }
    return true;
}

// Función para encontrar e imprimir los primos gemelos.
void buscargemelos(const vector<int>& v) {
    cout << "BUSCANDO PRIMOS GEMELOS..." << endl;
    // Recorre el vector hasta el penultimo elemento para evitar un acceso fuera de limites.
    for (size_t i = 0; i < v.size() - 1; i++) {
        if (v[i + 1] - v[i] == 2) {
            cout << "(" << v[i] << ", " << v[i + 1] << ") son primos gemelos" << endl;
        }
    }
}

// Función para encontrar y almacenar los números primos.
void buscarprimos(int cantidad) {
    vector<int> primos;
    
    // Recorremos los números desde 2 hasta la cantidad especificada.
    for (int i = 2; i <= cantidad; i++) {
        if (esPrimo(i)) {
            primos.push_back(i); // Agregar el primo al final del vector.
            cout << i << " es un primo" << endl;
        }
    }

    cout << "\n" << primos.size() << " primos encontrados." << endl;

    // Llamamos a la funcion para buscar gemelos con el vector de primos.
    buscargemelos(primos);
}

int main() {
    int cantidad;
    do {
        cout << "Ingresa un numero entre 1 y 50" << endl;
        cin >> cantidad;
    } while (cantidad < 1 || cantidad > 50);

    buscarprimos(cantidad);
    getch();
    return 0;
}