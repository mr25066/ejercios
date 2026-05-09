#include <iostream>

void sumarConstante(int a, int b) {
    int suma = a + b;
    std::cout << "La suma es: " << suma << std::endl;
}

int main() {
    sumarConstante(10, 5);
    sumarConstante(1000, 2000);
    return 0;
}