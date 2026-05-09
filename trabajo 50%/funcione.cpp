#include "producto.h"

producto* inicio = nullptr; // Puntero al primer nodo

// Agregar producto al final de la lista
void agregarproductos() {
    producto* nuevo = new producto();

    cout << "\nIngrese el código del producto: ";
    cin >> nuevo->codigo;
    cin.ignore();
    cout << "Ingrese el nombre del producto: ";
    getline(cin, nuevo->nombre);
    cout << "Ingrese la cantidad: ";
    cin >> nuevo->cantidad;
    cout << "Ingrese el precio: ";
    cin >> nuevo->precio;

    nuevo->siguiente = nullptr;

    if (inicio == nullptr) {
        inicio = nuevo;
    } else {
        producto* temp = inicio;
        while (temp->siguiente != nullptr)
            temp = temp->siguiente;
        temp->siguiente = nuevo;
    }

    cout << "\n✅ Producto agregado correctamente.\n";
}

// Mostrar todos los productos
void mostrarproductos() {
    if (inicio == nullptr) {
        cout << "\n📦 No hay productos en el inventario.\n";
        return;
    }

    cout << "\n--- LISTA DE PRODUCTOS ---\n";
    producto* temp = inicio;
    while (temp != nullptr) {
        cout << "Código: " << temp->codigo
             << " | Nombre: " << temp->nombre
             << " | Cantidad: " << temp->cantidad
             << " | Precio: $" << temp->precio << endl;
        temp = temp->siguiente;
    }
}

// Buscar producto por código
producto* buscarproducto(int codigo) {
    producto* temp = inicio;
    while (temp != nullptr) {
        if (temp->codigo == codigo)
            return temp;
        temp = temp->siguiente;
    }
    return nullptr;
}

// Eliminar producto
void eliminarproducto() {
    if (inicio == nullptr) {
        cout << "\n❌ No hay productos para eliminar.\n";
        return;
    }

    int codigo;
    cout << "\nIngrese el código del producto a eliminar: ";
    cin >> codigo;

    producto* temp = inicio;
    producto* anterior = nullptr;

    while (temp != nullptr && temp->codigo != codigo) {
        anterior = temp;
        temp = temp->siguiente;
    }

    if (temp == nullptr) {
        cout << "\n⚠️ Producto no encontrado.\n";
        return;
    }

    if (anterior == nullptr) {
        inicio = inicio->siguiente;
    } else {
        anterior->siguiente = temp->siguiente;
    }

    delete temp;
    cout << "\n✅ Producto eliminado correctamente.\n";
} // <--- Esta es la llave final que cierra la función


// Modificar cantidad o precio
void modificarproducto() {
    if (inicio == nullptr) {
        cout << "\n❌ No hay productos en el inventario.\n";
        return;
    }

    int codigo;
    cout << "\nIngrese el código del producto a modificar: ";
    cin >> codigo;

    producto* prod = buscarproducto(codigo);
    if (prod == nullptr) {
        cout << "\n⚠️ Producto no encontrado.\n";
        return;
    }

    int opcion;
    cout << "\n¿Qué desea modificar?\n";
    cout << "1. Cantidad\n";
    cout << "2. Precio\n";
    cout << "Opción: ";
    cin >> opcion;

    if (opcion == 1) {
        cout << "Ingrese la nueva cantidad: ";
        cin >> prod->cantidad;
        cout << "\n✅ Cantidad actualizada.\n";
    } else if (opcion == 2) {
        cout << "Ingrese el nuevo precio: ";
        cin >> prod->precio;
        cout << "\n✅ Precio actualizado.\n";
    } else {
        cout << "\n⚠️ Opción no válida.\n";
    }
}

// Calcular valor total del inventario
void calculavalortotal() {
    if (inicio == nullptr) {
        cout << "\n📦 No hay productos en el inventario.\n";
        return;
    }

    float total = 0;
    producto* temp = inicio;
    while (temp != nullptr) {
        total += temp->cantidad * temp->precio;
        temp = temp->siguiente;
    }

    cout << "\n💰 Valor total del inventario: $" << total << endl;
}