#include <iostream>
#include <vector>

int busquedaBinaria(const std::vector<int>& arr, int objetivo) {
    int izquierda = 0;
    int derecha = arr.size() - 1;
    while (izquierda <= derecha) {
        int medio = izquierda + (derecha - izquierda) / 2;
        if (arr[medio] == objetivo) {
            return medio; // Encontrado
        }
        if (arr[medio] < objetivo) {
            izquierda = medio + 1;
        } else {
            derecha = medio - 1;
        }
    }
    return -1; // No encontrado
}

int main() {
    std::vector<int> numeros = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
    int objetivo = 13;
    int indice = busquedaBinaria(numeros, objetivo);
    std::cout << "Elemento " << objetivo << " encontrado en el indice: " << indice << std::endl;
    return 0;
}