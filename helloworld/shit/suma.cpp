#include "suma.h"
#include <cmath>
#include <iostream>
using namespace std;

bool esprimo(int num){
   
    if (num <= 1) { // 0 y 1 no son primos
        return false;
    }
    if (num == 2) { // 2 es el único número primo par
        return true;
    }
    if (num % 2 == 0) { // Ningún otro número par es primo
        return false;
    }
    // Buscamos solo divisores impares a partir del 3
    for (int i = 3; i <= sqrt(num); i += 2) { 
        if (num % i == 0) {
            return false;
        }
    }
    return true; // Si no se encontraron divisores, es primo

 
   
    
 
 return true;
}