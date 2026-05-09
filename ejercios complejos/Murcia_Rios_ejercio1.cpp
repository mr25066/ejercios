#include <iostream>
#include "lista.h" 
using namespace std;

void probar(lista& l) { 
    
    cout << " ";
    l.Mostrar();
    
    if (l.simetriaperfecta()) {
        cout << "SI es simétrica" << endl;
    } else {
        cout << "Resultado Simetría: NO es simétrica." << endl;
    }
}

// ------------------------------------------------------------------

int main() {
    
    cout << "--- PRUEBA 1 ---" << endl;
    
    lista milista1;
    milista1.insertar(1);
    milista1.insertar(2);
    milista1.insertar(3);
    milista1.insertar(4);
    
    probar(milista1); 

    
    
   
    cout << "--- PRUEBA 2 ---" << endl;
    
   
    lista milista2; 
    milista2.insertar(1);
    milista2.insertar(2);
    milista2.insertar(2);
    milista2.insertar(1);
    
    probar(milista2);
    cout << "--- PRUEBA 3 ---" << endl; 

    lista milista3;
    milista3.insertar(1);
    milista3.insertar(3);
   milista3.insertar(5);
    milista3.insertar(2);
    milista3.insertar(1)

    return 0;
}