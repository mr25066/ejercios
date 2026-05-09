#include <iostream>
#include <string>
#include <algorithm> // Para la funcion transform
#include <conio.h>

// Funcion que verifica si una cadena es un palindromo
bool esPalindromo(std::string cadena) {
    // 1. Convertir la cadena a minusculas para una comparacion insensible a mayusculas
    std::transform(cadena.begin(), cadena.end(), cadena.begin(), ::tolower);

    // 2. Eliminar espacios y otros caracteres no alfabeticos para una verificacion mas robusta
    std::string cadenaLimpia = "";
    for (char c : cadena) {
        if (std::isalnum(c)) { // Comprueba si el caracter es alfanumerico
            cadenaLimpia += c;
        }
    }

    // 3. Usar dos punteros (uno al inicio y otro al final)
    int izquierda = 0;
    int derecha = cadenaLimpia.length() - 1;

    // 4. Mover los punteros hacia el centro, comparando caracteres
    while (izquierda < derecha) {
        if (cadenaLimpia[izquierda] != cadenaLimpia[derecha]) {
            return false; // Si los caracteres no coinciden, no es un palindromo
        }
        izquierda++;
        derecha--;
    }

    // 5. Si el bucle termina, todos los caracteres coinciden
    return true;
}

int main() {
    std::string texto1 = "anita lava la tina";
    std::string texto2 = "hola mundo";
    std::string texto3 = "reconocer";

    if (esPalindromo(texto1)) {
        std::cout << "\"" << texto1 << "\" es un palindromo." << std::endl;
    } else {
        std::cout << "\"" << texto1 << "\" no es un palindromo." << std::endl;
    }

    if (esPalindromo(texto2)) {
        std::cout << "\"" << texto2 << "\" es un palindromo." << std::endl;
    } else {
        std::cout << "\"" << texto2 << "\" no es un palindromo." << std::endl;
    }

    if (esPalindromo(texto3)) {
        std::cout << "\"" << texto3 << "\" es un palindromo." << std::endl;
    } else {
        std::cout << "\"" << texto3 << "\" no es un palindromo." << std::endl;
    }
    getch();
    return 0;
}