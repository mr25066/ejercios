#include <iostream>
using namespace std;

// Función que ordena usando el método de burbuja y punteros
void ordenarBurbuja(int* arr, int tam) {
    for (int i = 0; i < tam - 1; i++) {
        for (int j = 0; j < tam - i - 1; j++) {
            if (*(arr + j) > *(arr + j + 1)) {
                int temp = *(arr + j);
                *(arr + j) = *(arr + j + 1);
                *(arr + j + 1) = temp;
            }
        }
    }
}

int main() {
    int arr[5] = {7, 3, 9, 1, 5};

    // A. Array original
    cout << "Array original: ";
    for (int i = 0; i < 5; i++) cout << arr[i] << " ";
    cout << endl;

    // B. Dirección del primer elemento
    cout << "Direccion del primer elemento: " << &arr[0] << endl;

    // Ordenar el array
    ordenarBurbuja(arr, 5);

    // C. Array ordenado
    cout << "Array ordenado: ";
    for (int i = 0; i < 5; i++) cout << arr[i] << " ";
    cout << endl;

    return 0;
}
