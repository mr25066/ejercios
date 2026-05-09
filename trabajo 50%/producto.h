#ifndef PRODUCTO_H
#define PRODUCTO_H

#include <iostream>
#include <string>
using namespace std;

struct producto {
    int codigo;
    string nombre;
    int cantidad;
    float precio;
    producto* siguiente;
};

// Declaraciones de funciones
void agregarproductos();
void mostrarproductos();
producto* buscarproducto(int codigo);
void eliminarproducto();
void modificarproducto();
void calculavalortotal();

#endif