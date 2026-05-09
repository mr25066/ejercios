#include "producto.h"

int main() {
    int opcion;
    do {
        cout << "\n===== MENÚ DE INVENTARIO =====\n";
        cout << "1. Agregar producto\n";
        cout << "2. Eliminar producto\n";
        cout << "3. Buscar producto\n";
        cout << "4. Modificar cantidad o precio\n";
        cout << "5. Mostrar todos los productos\n";
        cout << "6. Calcular valor total del inventario\n";
        cout << "7. Salir\n";
        cout << "Seleccione una opción: ";
        cin >> opcion;

        switch (opcion) {
            case 1: agregarproductos(); break;
            case 2: eliminarproducto(); break;
            case 3: {
                int codigo;
                cout << "\nIngrese el código a buscar: ";
                cin >> codigo;
                producto* prod = buscarproducto(codigo);
                if (prod != nullptr) {
                    cout << "\nProducto encontrado:\n";
                    cout << "Código: " << prod->codigo
                         << " | Nombre: " << prod->nombre
                         << " | Cantidad: " << prod->cantidad
                         << " | Precio: $" << prod->precio << endl;
                } else {
                    cout << "\n⚠️ Producto no encontrado.\n";
                }
                break;
            }
            case 4: modificarproducto(); break;
            case 5: mostrarproductos(); break;
            case 6: calculavalortotal(); break;
            case 7: cout << "\n👋 Saliendo del programa...\n"; break;
            default: cout << "\n⚠️ Opción no válida.\n";
        }

    } while (opcion != 7);

    return 0;
}