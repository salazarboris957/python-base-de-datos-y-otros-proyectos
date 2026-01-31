#include "Cola.h"
#include "../main/Validacion.h";
Cola::Cola() {
    raiz = NULL;
    fondo = NULL;
}

Cola::~Cola() {
    Nodo* reco = raiz;
    Nodo* bor;
    while (reco != NULL) {
        bor = reco;
        reco = reco->sig;
        delete bor;
    }
}

void Cola::insertar(int x) {
    Nodo* nuevo;
    nuevo = new Nodo();
    nuevo->info = x;
    nuevo->sig = NULL;
    if (vacia()) {
        raiz = nuevo;
        fondo = nuevo;
    }
    else {
        fondo->sig = nuevo;
        fondo = nuevo;
    }
}

int Cola::extraer() {
    if (!vacia()) {
        int informacion = raiz->info;
        Nodo* bor = raiz;
        if (raiz == fondo) {
            raiz = NULL;
            fondo = NULL;
        }
        else {
            raiz = raiz->sig;
        }
        delete bor;
        return informacion;
    }
    else {
        return -1; // Indica que la cola está vacía
    }
}

void Cola::imprimir() {
    Nodo* reco = raiz;
    cout << "Listado de todos los elementos de la cola.\n\n";
    while (reco != NULL) {
        cout << reco->info << " -> ";
        reco = reco->sig;
    }
    cout << "NULL" << endl;
    cout << "\n";
}

bool Cola::vacia() {
    if (raiz == NULL)
        return true;
    else
        return false;
}

void Cola::inicializar() {
    insertar(6); // Primero en entrar, Primero en Salir
    insertar(12);
    insertar(18);
    insertar(25);
    insertar(33);
    insertar(47);
}
void Cola::menuCola() {
    inicializar();
    int opcion = 0;
    int elemento = 0;
    do {
        cout << "Menu Cola" << endl;
        cout << "1. Insertar" << endl;
        cout << "2. Extraer" << endl;
        cout << "3. Imprimir" << endl;
        cout << "4. Volver" << endl;
        opcion = validarNumero("\nElije una opcion: ");
        system("cls");
            switch (opcion) {
            case 1:
                int elemento;

                cout << "Insertar números (0 para salir):" << endl;

                while (true) {
                    cout << "\nIngrese Número: ";
                    cin >> elemento;
                    if (elemento == 0) {
                        system("cls");
                        break;
                    }else{                     
                            insertar(elemento); 
                            cout << "\n"; imprimir();
                        }
                }
                break;
            case 2:
                cout << "Extraer" << endl;
                cout << "Extraemos elemento de la cola: \n" << extraer() << "\n";
                system("pause");
                system("cls");
                break;
            case 3:
                imprimir();  
                system("pause");
                system("cls");
                break;
            default:
                cout << "Opción no válida.\n";
                break;
            }
        

    } while (opcion != 4);
}
