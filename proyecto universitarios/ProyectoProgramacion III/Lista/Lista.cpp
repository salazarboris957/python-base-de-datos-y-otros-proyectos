#include <iostream>
#include "../Lista/Lista.h"
#include "../main/Validacion.h"

using namespace std;

ListaEnlazada::ListaEnlazada() {
    cabeza = nullptr;
}

ListaEnlazada::~ListaEnlazada() {
    liberarLista();
}

// Insertar al final
void ListaEnlazada::insertarFinal(int valor) {
    Nodo* nuevo = new Nodo(valor);

    if (!cabeza) {
        cabeza = nuevo;
        return;
    }

    Nodo* temp = cabeza;
    while (temp->siguiente) temp = temp->siguiente;
    temp->siguiente = nuevo;
}

// Eliminar por valor
void ListaEnlazada::eliminarNodo(int valor) {
    Nodo* actual = cabeza;
    Nodo* anterior = nullptr;

    while (actual) {
        if (actual->numero == valor) {
            if (!anterior)
                cabeza = actual->siguiente;
            else
                anterior->siguiente = actual->siguiente;

            delete actual;
            cout << "Elemento eliminado." << endl;
            return;
        }
        anterior = actual;
        actual = actual->siguiente;
    }
    cout << "Elemento no encontrado." << endl;
}

// Buscar un número
void ListaEnlazada::buscarElemento(int valor) {
    Nodo* temp = cabeza;
    while (temp) {
        if (temp->numero == valor) {
            cout << "Elemento encontrado: " << valor << endl;
            return;
        }
        temp = temp->siguiente;
    }
    cout << "Elemento no encontrado." << endl;
}

// Visualizar la lista
void ListaEnlazada::visualizarLista() {
    if (!cabeza) {
        cout << "Lista vacía." << endl;
        return;
    }

    cout << "Contenido de la lista: \n\n";
    Nodo* temp = cabeza;
    while (temp) {
        cout << temp->numero << " -> ";
        temp = temp->siguiente;
    }
    cout << "NULL\n\n" << endl;
}

// Liberar memoria
void ListaEnlazada::liberarLista() {
    Nodo* temp;
    while (cabeza) {
        temp = cabeza;
        cabeza = cabeza->siguiente;
        delete temp;
    }
}

void ListaEnlazada::inicializacion() {
    insertarFinal(7);
    insertarFinal(13);
    insertarFinal(22);
    insertarFinal(31);
    insertarFinal(56);  
}

void ListaEnlazada::mostrarMenu() {
    inicializacion();
    int opcion;

    do {
        cout << "\n--- Lista Enlazada ---" << endl;
        cout << "1. Insertar elemento" << endl;
        cout << "2. Eliminar elemento" << endl;
        cout << "3. Buscar elemento" << endl;
        cout << "4. Visualizar estructura" << endl;
        cout << "5. Volver" << endl;
        opcion = validarNumero("\nElije una opcion: ");
        system("cls");
        switch (opcion) {
        case 1:
            int valor;
            cout << "Ingresa números para insertar (0 para salir):\n";
            while (true) {
                cout << "\nIngrese Número: ";
                cin >> valor;
                if (valor == 0) {
                    system("cls");
                    break;
                }
                else {
                    insertarFinal(valor);
                    cout << "\n"; visualizarLista();
                }
            }
            break;
        case 2:
            cout << "Número a eliminar: ";
            cin >> valor;
            eliminarNodo(valor);
            break;
        case 3:
            cout << "Número a buscar: ";
            cin >> valor;
            buscarElemento(valor);
            break;
        case 4:
            visualizarLista();
            system("pause");
            system("cls");
            break;
        case 5:
            liberarLista();
            cout << "Programa finalizado." << endl;
            break;
        default:
            cout << "Opción no válida." << endl;
        }

    } while (opcion != 5);
}
