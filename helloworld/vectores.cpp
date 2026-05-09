#include <iostream>
#include <string>
#include <conio.h>
using namespace std;

int main(){
    string nombre = "carlos";
    string nombre_generado = ""; // Corregido el nombre de la variable
    
    nombre_generado += nombre[0];
    cout << "Inicia la letra:" << nombre[0] << "\n";
    cout << "Nombre actual: " << nombre_generado << "\n\n";

    for (size_t i = 1; i < nombre.length(); i++) {
        int valor_actual = nombre[i];
        int valor_anterior = nombre[i - 1];
        int diferencia = valor_actual - valor_anterior;

        if (diferencia > 0) {
            cout << "suma: " << diferencia << " al valor: " << nombre[i - 1] << " para obtener: " << nombre[i] << "\n";
        } else if (diferencia < 0) {
            cout << "resta: " << -diferencia << " al valor: " << nombre[i - 1] << " para obtener: " << nombre[i] << "\n";
        } else {
            cout << "el valor se mantiene: " << nombre[i] << "\n";
        }

    }
     getch();
    return 0;
}
