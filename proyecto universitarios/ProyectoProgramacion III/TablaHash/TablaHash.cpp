#include "../TablaHash/TablaHash.h"
#include "../main/Validacion.h"
#include <iostream>
using namespace std;

Hash::Hash(string c, int v) {
    clave = c;
    valor = v;
    siguiente = nullptr;
}

int TablaHash::hash(string clave) {
    int suma = 0;
    for (char c : clave) {
        suma += c;
    }
    return suma % TAM_TABLA;
}

TablaHash::TablaHash() {
    for (int i = 0; i < TAM_TABLA; ++i) {
        tabla[i] = nullptr;
    }
}

TablaHash::~TablaHash() {
    for (int i = 0; i < TAM_TABLA; ++i) {
        Hash* actual = tabla[i];
        while (actual) {
            Hash* temp = actual;
            actual = actual->siguiente;
            delete temp;
        }
    }
}

void TablaHash::insertar(string clave, int valor) {
    int indice = hash(clave);
    Hash* actual = tabla[indice];
    while (actual) {
        if (actual->clave == clave) {
            cout << "La clave \"" << clave << "\" ya existe. No se puede insertar duplicados.\n";
            return;
        }
        actual = actual->siguiente;
    }
    Hash* nuevo = new Hash(clave, valor);
    nuevo->siguiente = tabla[indice];
    tabla[indice] = nuevo;
    cout << "Clave \"" << clave << "\" insertada exitosamente.\n";
}

bool TablaHash::buscar(string clave, int& valorEncontrado) {
    int indice = hash(clave);
    Hash* actual = tabla[indice];
    while (actual) {
        if (actual->clave == clave) {
            valorEncontrado = actual->valor;
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

bool TablaHash::eliminar(string clave) {
    int indice = hash(clave);
    Hash* actual = tabla[indice];
    Hash* anterior = nullptr;

    while (actual) {
        if (actual->clave == clave) {
            if (anterior) {
                anterior->siguiente = actual->siguiente;
            }
            else {
                tabla[indice] = actual->siguiente;
            }
            delete actual;
            cout << "Clave \"" << clave << "\" eliminada exitosamente.\n";
            return true;
        }
        anterior = actual;
        actual = actual->siguiente;
    }
    cout << "Clave \"" << clave << "\" no encontrada. No se pudo eliminar.\n";
    return false;
}

void TablaHash::mostrar() {
    for (int i = 0; i < TAM_TABLA; ++i) {
        cout << "[" << i << "] ";
        Hash* actual = tabla[i];
        while (actual) {
            cout << "(" << actual->clave << ": " << actual->valor << ") -> ";
            actual = actual->siguiente;
        }
        cout << "fin de nodos\n";
    }
}

void TablaHash::incializar() {
    insertar("Claudia", 29);
    insertar("Pedro", 25);
    insertar("Ana", 31);
    insertar("Luis", 27);
    insertar("Jose", 27);
    }
void TablaHash::menuTablaHash() {
    incializar();
    int opcion;
    string clave;
    int valor;

    do { 
        system("cls");
        cout << "\n--- Menu Tabla Hash ---\n";
        cout << "1. Insertar\n";
        cout << "2. Buscar\n";
        cout << "3. Eliminar\n";
        cout << "4. Mostrar tabla\n";
        cout << "5. Volver\n";
        opcion = validarNumero("\nElije una opcion: ");
        system("cls");


        switch (opcion) {
        case 1:
            cout << "Ingrese clave: ";
            cin >> clave;
            cout << "Ingrese valor: ";
            cin >> valor;
            insertar(clave, valor);
            break;
        case 2:
            cout << "Ingrese clave a buscar: ";
            cin >> clave;
            if (buscar(clave, valor))
                cout << "Valor encontrado: " << valor << endl;
            else
                cout << "Clave no encontrada.\n";
            break;
        case 3:
            cout << "Ingrese clave a eliminar: ";
            cin >> clave;
            if (eliminar(clave))
                cout << "Elemento eliminado.\n";
            else
                cout << "Clave no encontrada.\n";
            break;
        case 4:
            mostrar();
            system("pause");
            system("cls");
            break;
        case 5:
            break;
        default:
            cout << "Opcion invalida.\n";
        }
    } while (opcion != 5);
}

