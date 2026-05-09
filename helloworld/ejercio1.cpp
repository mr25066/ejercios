#include <iostream>
#include <cstring>

int main() {
    // 1. Reemplaza "Nombre Apellido" con tu nombre completo
    char miNombre[] = "Javi"; 
    int miValor[strlen(miNombre)];
    int diferencia = 0;

    // 2. Aquí está la lógica personalizada:
    // En este caso, sumaremos el valor de la primera letra a todas las demás
    // y restaremos la posición del caracter (índice)
    
    // Obtener el valor ASCII de la primera letra
    int valorPrimeraLetra = static_cast<int>(miNombre[0]);

    for (int i = 0; i < strlen(miNombre); i++) {
        // Almacenar el valor original del caracter
        miValor[i] = static_cast<int>(miNombre[i]);

        // Operación: sumar el valor de la primera letra
        // y restar la posición del caracter (i)
        miNombre[i] += valorPrimeraLetra - i;

        // Calcular la diferencia aplicada
        diferencia = static_cast<int>(miNombre[i]) - miValor[i];

        // Imprimir el resultado
        std::cout << "Original: " << static_cast<char>(miValor[i]) 
                  << " (ASCII: " << miValor[i] << ") -> "
                  << "Nuevo: " << miNombre[i] 
                  << " (ASCII: " << static_cast<int>(miNombre[i]) << ") "
                  << "Diferencia: " << diferencia << std::endl;
    }

    return 0;
}