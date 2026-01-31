#include "../Cola/Cola.h"
#include "../Pila/Pila.h"
#include "../Lista/Lista.h"
#include "../AVL/AVL.h"
#include "Validacion.h";
#include "../ArbolBinario/Binario.h"
#include "../TablaHash/TablaHash.h"
#include "../ArbolB/ArbolB.h"


void menuPrincipal() {
    ListaEnlazada* lista = new ListaEnlazada();
    Pila* pila1 = new Pila();
    Cola* cola1 = new Cola();
    AVL* avl = new AVL();
    ArbolBinario* binario = new ArbolBinario();
    TablaHash* Hash = new TablaHash();
    ArbolB* arbolB = new ArbolB(3);

    int opcion;
    do {
        system("cls");
        cout << "\nMenu Principal\n" << endl;
        cout << "1. Lista            " << endl;
        cout << "2. Cola             " << endl;
        cout << "3. Pila             " << endl;
        cout << "4. Arbol Binario    " << endl;
        cout << "5. Arbol AVL        " << endl;
        cout << "6. Arbol B          " << endl;
        cout << "7. Tabla Hash       " << endl;
        cout << "8. Salir            " << endl;

        opcion = validarNumero("\nElije una opcion: ");
        system("cls");

        if (opcion == 8) {
            string salir;
            cout << "Al Salir todos los cambios se perderán :(" << endl;
            cout << "\n¿Realmente desea salir? (Y/N): ";
            cin >> salir;
            if (salir == "y" || salir == "Y") {
                break;
            }
            else {
                opcion = 0; 
                continue;
                
            }
        }
        else {
            switch (opcion) {
            case 1:
                lista->mostrarMenu();
                break;
            case 2:
                cola1->menuCola();
                break;
            case 3:
                pila1->menuPila();
                break;
            case 4:
                binario->menu();
                break;
            case 5:
                avl->mostrarMenu();
                break;
            case 6:
                arbolB->menu();
                break;
            case 7:
                Hash->menuTablaHash();
                break;
            default:
                cout << "Opción inválida. Intenta de nuevo." << endl;
                break;
            }
        }
    } while (opcion != 8);
}

int main() {
    menuPrincipal();
    return 0;
}