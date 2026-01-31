#include "../AVL/AVL.h"
#include "../main/Validacion.h";
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <queue>

using namespace std;

Nodo::Nodo(int v) : valor(v), izquierdo(nullptr), derecho(nullptr), altura(1) {}

AVL::AVL() : raiz(nullptr) {}

AVL::~AVL() {
    destruir(raiz);
}

int AVL::altura(Nodo* n) {
    return n ? n->altura : 0;
}

void AVL::actualizarAltura(Nodo* n) {
    n->altura = 1 + max(altura(n->izquierdo), altura(n->derecho));
}

int AVL::balance(Nodo* n) {
    return n ? altura(n->izquierdo) - altura(n->derecho) : 0;
}

Nodo* AVL::rotarIzq(Nodo* x) {
    Nodo* y = x->derecho;
    Nodo* T2 = y->izquierdo;
    y->izquierdo = x;
    x->derecho = T2;
    actualizarAltura(x);
    actualizarAltura(y);
    return y;
}

Nodo* AVL::rotarDer(Nodo* y) {
    Nodo* x = y->izquierdo;
    Nodo* T2 = x->derecho;
    x->derecho = y;
    y->izquierdo = T2;
    actualizarAltura(y);
    actualizarAltura(x);
    return x;
}

Nodo* AVL::insertar(Nodo* nodo, int valor) {
    if (!nodo) return new Nodo(valor);
    if (valor < nodo->valor)
        nodo->izquierdo = insertar(nodo->izquierdo, valor);
    else if (valor > nodo->valor)
        nodo->derecho = insertar(nodo->derecho, valor);
    else
        return nodo;

    actualizarAltura(nodo);
    int b = balance(nodo);

    if (b > 1 && valor < nodo->izquierdo->valor)
        return rotarDer(nodo);
    if (b < -1 && valor > nodo->derecho->valor)
        return rotarIzq(nodo);
    if (b > 1 && valor > nodo->izquierdo->valor) {
        nodo->izquierdo = rotarIzq(nodo->izquierdo);
        return rotarDer(nodo);
    }
    if (b < -1 && valor < nodo->derecho->valor) {
        nodo->derecho = rotarDer(nodo->derecho);
        return rotarIzq(nodo);
    }

    return nodo;
}

void AVL::insertar(int valor) {
    raiz = insertar(raiz, valor);
}

Nodo* AVL::minValorNodo(Nodo* nodo) {
    Nodo* actual = nodo;
    while (actual && actual->izquierdo)
        actual = actual->izquierdo;
    return actual;
}

Nodo* AVL::eliminar(Nodo* nodo, int valor) {
    if (!nodo) return nodo;

    if (valor < nodo->valor)
        nodo->izquierdo = eliminar(nodo->izquierdo, valor);
    else if (valor > nodo->valor)
        nodo->derecho = eliminar(nodo->derecho, valor);
    else {
        if (!nodo->izquierdo || !nodo->derecho) {
            Nodo* temp = nodo->izquierdo ? nodo->izquierdo : nodo->derecho;
            if (!temp) {
                temp = nodo;
                nodo = nullptr;
            }
            else {
                *nodo = *temp;
            }
            delete temp;
        }
        else {
            Nodo* temp = minValorNodo(nodo->derecho);
            nodo->valor = temp->valor;
            nodo->derecho = eliminar(nodo->derecho, temp->valor);
        }
    }

    if (!nodo) return nodo;

    actualizarAltura(nodo);
    int b = balance(nodo);

    if (b > 1 && balance(nodo->izquierdo) >= 0)
        return rotarDer(nodo);
    if (b > 1 && balance(nodo->izquierdo) < 0) {
        nodo->izquierdo = rotarIzq(nodo->izquierdo);
        return rotarDer(nodo);
    }
    if (b < -1 && balance(nodo->derecho) <= 0)
        return rotarIzq(nodo);
    if (b < -1 && balance(nodo->derecho) > 0) {
        nodo->derecho = rotarDer(nodo->derecho);
        return rotarIzq(nodo);
    }

    return nodo;
}

void AVL::eliminar(int valor) {
    raiz = eliminar(raiz, valor);
}

bool AVL::buscar(Nodo* nodo, int valor) {
    if (!nodo) return false;
    if (valor == nodo->valor) return true;
    if (valor < nodo->valor)
        return buscar(nodo->izquierdo, valor);
    else
        return buscar(nodo->derecho, valor);
}

bool AVL::buscar(int valor) {
    return buscar(raiz, valor);
}

void AVL::recorrerInorden(Nodo* nodo) {
    if (!nodo) return;
    recorrerInorden(nodo->izquierdo);
    cout << nodo->valor << " ";
    recorrerInorden(nodo->derecho);
}

void AVL::recorrerPreorden(Nodo* nodo) {
    if (!nodo) return;
    cout << nodo->valor << " ";
    recorrerPreorden(nodo->izquierdo);
    recorrerPreorden(nodo->derecho);
}

void AVL::recorrerPostorden(Nodo* nodo) {
    if (!nodo) return;
    recorrerPostorden(nodo->izquierdo);
    recorrerPostorden(nodo->derecho);
    cout << nodo->valor << " ";
}

void AVL::recorrerInorden() {
    recorrerInorden(raiz);
    cout << endl;
}

void AVL::recorrerPreorden() {
    recorrerPreorden(raiz);
    cout << endl;
}

void AVL::recorrerPostorden() {
    recorrerPostorden(raiz);
    cout << endl;
}

string centrar(int val, int w) {
    stringstream ss;
    ss << val;
    string s = ss.str();
    int pad = (w - s.size()) / 2;
    return string(pad, ' ') + s + string(w - pad - s.size(), ' ');
}

void AVL::imprimirArbol(Nodo* root) {
    if (!root) return;

    vector<Nodo*> nivelActual;
    nivelActual.push_back(root);
    int alturaMax = root->altura;
    int ancho = pow(2, alturaMax) * 3;

    for (int nivel = 0; nivel < alturaMax; nivel++) {
        vector<Nodo*> siguienteNivel;
        string lineaNodos, lineaRamas;

        int espacioEntre = ancho / (nivelActual.size() + 1);

        for (int i = 0; i < nivelActual.size(); ++i) {
            Nodo* nodo = nivelActual[i];
            string contenido = nodo ? centrar(nodo->valor, 3) : "   ";
            int espacioIzq = espacioEntre * (i + 1);

            lineaNodos += string(espacioIzq - lineaNodos.length(), ' ') + contenido;

            if (nivel < alturaMax - 1) {
                if (nodo && (nodo->izquierdo || nodo->derecho)) {
                    lineaRamas += string(espacioIzq - lineaRamas.length() - 1, ' ');
                    lineaRamas += (nodo->izquierdo ? "/" : " ");
                    lineaRamas += " ";
                    lineaRamas += (nodo->derecho ? "\\" : " ");
                }
                else {
                    lineaRamas += string(espacioIzq - lineaRamas.length(), ' ') + "   ";
                }
            }

            if (nodo) {
                siguienteNivel.push_back(nodo->izquierdo);
                siguienteNivel.push_back(nodo->derecho);
            }
            else {
                siguienteNivel.push_back(nullptr);
                siguienteNivel.push_back(nullptr);
            }
        }

        cout << lineaNodos << endl;
        if (!lineaRamas.empty())
            cout << lineaRamas << endl;

        nivelActual = siguienteNivel;
    }
}

void AVL::mostrar() {
    imprimirArbol(raiz);
}

void AVL::destruir(Nodo* n) {
    if (!n) return;
    destruir(n->izquierdo);
    destruir(n->derecho);
    delete n;
}

void AVL::inicializar() {
    insertar(50);
    insertar(17);
    insertar(72);
    insertar(12);
    insertar(23);
    insertar(54);
    insertar(76);
    insertar(9);
    insertar(14);
    insertar(19);
    insertar(67);
}
void AVL::mostrarMenu() {
    inicializar();
    int opcion, valor;

    do {
        cout << "\n--- MENU AVL ---\n";
        cout << "1. Insertar valor\n";
        cout << "2. Eliminar valor\n";
        cout << "3. Buscar valor\n";
        cout << "4. Mostrar arbol\n";
        cout << "5. Recorrido inorden\n";
        cout << "6. Recorrido preorden\n";
        cout << "7. Recorrido postorden\n";
        cout << "8. Salir\n";
        opcion = validarNumero("\nElije una opcion: ");
        system("cls");
        switch (opcion) {
        case 1:
            cout << "Ingresa números para insertar (0 para salir):\n\n";
            while (true) {
                
                cout << "\nIngrese Número: ";
                cin >> valor;
                if (valor == 0) {
                    system("cls");
                    break;
                }
                else {
                    insertar(valor);
                    cout << "\n"; mostrar();
                }
            }
            break;
        case 2:
            cout << "Valor a eliminar: ";
            cin >> valor;
            eliminar(valor);
            break;
        case 3:
            cout << "Valor a buscar: ";
            cin >> valor;
            cout << (buscar(valor) ? "Existe.\n" : "No existe.\n");
            break;
        case 4:
            mostrar();
            system("pause");
            system("cls");
            break;
        case 5:
            cout << "Inorden: ";
            recorrerInorden();
            system("pause");
            system("cls");
            break;
        case 6:
            cout << "Preorden: ";
            recorrerPreorden();
            system("pause");
            system("cls");
            break;
        case 7:
            cout << "Postorden: ";
            recorrerPostorden();
            system("pause");
            system("cls");
            break;
        case 8:
            
            break;
        default:
            cout << "Opcion invalida.\n";
        }
    } while (opcion != 8);

}