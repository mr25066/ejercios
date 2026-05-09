#include <iostream>
#include <cmath>
using namespace std;

// Función que verifica si un número es primo y modifica por referencia si no lo es
bool esPrimo(int& num) {
    const int LIMITE = 2; // límite inferior

    if (num < LIMITE) return false;

    for (int i = LIMITE; i <= sqrt(num); i++) {
        if (num % i == 0) {
            // No es primo
            // Buscar el primo menor más cercano
            int nuevo = num - 1;
            while (nuevo >= LIMITE) {
                bool primo = true;
                for (int j = LIMITE; j <= sqrt(nuevo); j++) {
                    if (nuevo % j == 0) {
                        primo = false;
                        break;
                    }
                }
                if (primo) {
                    num = nuevo; // modifica el número por referencia
                    break;
                }
                nuevo--;
            }
            return false;
        }
    }
    return true;
}

int main() {
    int numeros[] = {15, 17, 20};
    const int tam = 3;

    for (int i = 0; i < tam; i++) {
        int& ref = numeros[i];
        bool primoOriginal = esPrimo(ref);

        cout << "Número original: " << numeros[i]
             << (primoOriginal ? " era primo." : " no era primo.") << endl;
        cout << "Valor actual (puede estar modificado): " << ref
             << " en direccion " << &ref << endl;
        cout << "-----------------------------" << endl;
    }

    return 0;
}
