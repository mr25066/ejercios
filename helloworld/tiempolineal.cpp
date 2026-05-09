#include <iostream>
#include <vector>

int encontrarMaximo(const std::vector<int>& arr) {
    int maximo = arr[0];
    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] > maximo) {
            maximo = arr[i];
        }
    }
    return maximo;
}

int main() {
    std::vector<int> datos = {5, 2, 8, 1, 9, 4};
    int max = encontrarMaximo(datos);
    std::cout << "El valor maximo es: " << max << std::endl;
    return 0;
}