#include "../ArbolB/ArbolB.h"
#include "../main/Validacion.h"
#include <iostream>
#include <queue>
using namespace std;

// Constructor de NodoB
NodoB::NodoB(int _grado, bool _esHoja) {
    grado = _grado;
    esHoja = _esHoja;
    claves = new int[2 * grado - 1];
    hijos = new NodoB * [2 * grado];
    numClaves = 0;
}

// Destructor de NodoB
NodoB::~NodoB() {
    delete[] claves;
    if (!esHoja) {
        for (int i = 0; i <= numClaves; i++) {
            delete hijos[i];
        }
    }
    delete[] hijos;
}

// Recorrido Inorden
void NodoB::recorrerInorden() {
    int i;
    for (i = 0; i < numClaves; i++) {
        if (!esHoja) hijos[i]->recorrerInorden();
        cout << claves[i] << " ";
    }
    if (!esHoja) hijos[i]->recorrerInorden();
}

// Recorrido Preorden
void NodoB::recorrerPreorden() {
    for (int i = 0; i < numClaves; i++) {
        cout << claves[i] << " ";
        if (!esHoja) hijos[i]->recorrerPreorden();
    }
    if (!esHoja) hijos[numClaves]->recorrerPreorden();
}

// Recorrido Postorden
void NodoB::recorrerPostorden() {
    if (!esHoja) {
        for (int i = 0; i <= numClaves; i++) {
            hijos[i]->recorrerPostorden();
        }
    }
    for (int i = 0; i < numClaves; i++) {
        cout << claves[i] << " ";
    }
}

// Búsqueda de una clave
NodoB* NodoB::buscar(int clave) {
    int i = 0;
    while (i < numClaves && clave > claves[i]) i++;

    if (i < numClaves && claves[i] == clave) return this;
    if (esHoja) return nullptr;
    return hijos[i]->buscar(clave);
}

// Inserción en nodo no lleno
void NodoB::insertarNoLleno(int clave) {
    int i = numClaves - 1;
    if (esHoja) {
        while (i >= 0 && claves[i] > clave) {
            claves[i + 1] = claves[i];
            i--;
        }
        claves[i + 1] = clave;
        numClaves++;
    }
    else {
        while (i >= 0 && claves[i] > clave) i--;
        if (hijos[i + 1]->numClaves == 2 * grado - 1) {
            dividirHijo(i + 1, hijos[i + 1]);
            if (claves[i + 1] < clave) i++;
        }
        hijos[i + 1]->insertarNoLleno(clave);
    }
}

// División de un hijo
void NodoB::dividirHijo(int i, NodoB* y) {
    NodoB* z = new NodoB(y->grado, y->esHoja);
    z->numClaves = grado - 1;
    for (int j = 0; j < grado - 1; j++) {
        z->claves[j] = y->claves[j + grado];
    }
    if (!y->esHoja) {
        for (int j = 0; j < grado; j++) {
            z->hijos[j] = y->hijos[j + grado];
        }
    }
    y->numClaves = grado - 1;
    for (int j = numClaves; j >= i + 1; j--) {
        hijos[j + 1] = hijos[j];
    }
    hijos[i + 1] = z;
    for (int j = numClaves - 1; j >= i; j--) {
        claves[j + 1] = claves[j];
    }
    claves[i] = y->claves[grado - 1];
    numClaves++;
}

// Eliminación de una clave
void NodoB::eliminar(int clave) {
    int idx = encontrarClave(clave);
    if (idx < numClaves && claves[idx] == clave) {
        if (esHoja) {
            eliminarDeHoja(idx);
        }
        else {
            eliminarDeNoHoja(idx);
        }
    }
    else {
        if (esHoja) {
            cout << "La clave " << clave << " no existe en el arbol.\n";
            return;
        }
        bool ultimoHijo = (idx == numClaves);
        if (hijos[idx]->numClaves < grado) {
            llenarHijo(idx);
        }
        if (ultimoHijo && idx > numClaves) {
            hijos[idx - 1]->eliminar(clave);
        }
        else {
            hijos[idx]->eliminar(clave);
        }
    }
}

// Encontrar índice de una clave
int NodoB::encontrarClave(int clave) {
    int idx = 0;
    while (idx < numClaves && claves[idx] < clave) idx++;
    return idx;
}

// Eliminar de nodo hoja
void NodoB::eliminarDeHoja(int idx) {
    for (int i = idx + 1; i < numClaves; i++) {
        claves[i - 1] = claves[i];
    }
    numClaves--;
}

// Eliminar de nodo no hoja
void NodoB::eliminarDeNoHoja(int idx) {
    int clave = claves[idx];
    if (hijos[idx]->numClaves >= grado) {
        int predecesor = obtenerPredecesor(idx);
        claves[idx] = predecesor;
        hijos[idx]->eliminar(predecesor);
    }
    else if (hijos[idx + 1]->numClaves >= grado) {
        int sucesor = obtenerSucesor(idx);
        claves[idx] = sucesor;
        hijos[idx + 1]->eliminar(sucesor);
    }
    else {
        fusionar(idx);
        hijos[idx]->eliminar(clave);
    }
}

// Obtener predecesor
int NodoB::obtenerPredecesor(int idx) {
    NodoB* actual = hijos[idx];
    while (!actual->esHoja) {
        actual = actual->hijos[actual->numClaves];
    }
    return actual->claves[actual->numClaves - 1];
}

// Obtener sucesor
int NodoB::obtenerSucesor(int idx) {
    NodoB* actual = hijos[idx + 1];
    while (!actual->esHoja) {
        actual = actual->hijos[0];
    }
    return actual->claves[0];
}

// Llenar hijo
void NodoB::llenarHijo(int idx) {
    if (idx != 0 && hijos[idx - 1]->numClaves >= grado) {
        tomarClaveAnterior(idx);
    }
    else if (idx != numClaves && hijos[idx + 1]->numClaves >= grado) {
        tomarClaveSiguiente(idx);
    }
    else {
        if (idx != numClaves) {
            fusionar(idx);
        }
        else {
            fusionar(idx - 1);
        }
    }
}

// Tomar clave anterior
void NodoB::tomarClaveAnterior(int idx) {
    NodoB* hijo = hijos[idx];
    NodoB* hermano = hijos[idx - 1];

    for (int i = hijo->numClaves - 1; i >= 0; i--) {
        hijo->claves[i + 1] = hijo->claves[i];
    }
    if (!hijo->esHoja) {
        for (int i = hijo->numClaves; i >= 0; i--) {
            hijo->hijos[i + 1] = hijo->hijos[i];
        }
    }
    hijo->claves[0] = claves[idx - 1];
    if (!hijo->esHoja) {
        hijo->hijos[0] = hermano->hijos[hermano->numClaves];
    }
    claves[idx - 1] = hermano->claves[hermano->numClaves - 1];
    hijo->numClaves++;
    hermano->numClaves--;
}

// Tomar clave siguiente
void NodoB::tomarClaveSiguiente(int idx) {
    NodoB* hijo = hijos[idx];
    NodoB* hermano = hijos[idx + 1];

    hijo->claves[hijo->numClaves] = claves[idx];
    if (!hijo->esHoja) {
        hijo->hijos[hijo->numClaves + 1] = hermano->hijos[0];
    }
    claves[idx] = hermano->claves[0];
    for (int i = 1; i < hermano->numClaves; i++) {
        hermano->claves[i - 1] = hermano->claves[i];
    }
    if (!hermano->esHoja) {
        for (int i = 1; i <= hermano->numClaves; i++) {
            hermano->hijos[i - 1] = hermano->hijos[i];
        }
    }
    hijo->numClaves++;
    hermano->numClaves--;
}

// Fusionar nodos
void NodoB::fusionar(int idx) {
    NodoB* hijo = hijos[idx];
    NodoB* hermano = hijos[idx + 1];

    hijo->claves[grado - 1] = claves[idx];
    for (int i = 0; i < hermano->numClaves; i++) {
        hijo->claves[i + grado] = hermano->claves[i];
    }
    if (!hijo->esHoja) {
        for (int i = 0; i <= hermano->numClaves; i++) {
            hijo->hijos[i + grado] = hermano->hijos[i];
        }
    }
    for (int i = idx + 1; i < numClaves; i++) {
        claves[i - 1] = claves[i];
    }
    for (int i = idx + 2; i <= numClaves; i++) {
        hijos[i - 1] = hijos[i];
    }
    hijo->numClaves += hermano->numClaves + 1;
    numClaves--;
    delete hermano;
}

// Constructor de ArbolB
ArbolB::ArbolB(int _grado) {
    raiz = nullptr;
    grado = _grado;
}

// Destructor de ArbolB
ArbolB::~ArbolB() {
    if (raiz != nullptr) delete raiz;
}

// Insertar clave en el árbol
void ArbolB::insertar(int clave) {
    if (raiz == nullptr) {
        raiz = new NodoB(grado, true);
        raiz->claves[0] = clave;
        raiz->numClaves = 1;
    }
    else {
        if (raiz->numClaves == 2 * grado - 1) {
            NodoB* s = new NodoB(grado, false);
            s->hijos[0] = raiz;
            s->dividirHijo(0, raiz);
            int i = 0;
            if (s->claves[0] < clave) i++;
            s->hijos[i]->insertarNoLleno(clave);
            raiz = s;
        }
        else {
            raiz->insertarNoLleno(clave);
        }
    }
}

// Eliminar clave del árbol
void ArbolB::eliminar(int clave) {
    if (raiz == nullptr) {
        cout << "El arbol esta vacio.\n";
        return;
    }
    raiz->eliminar(clave);
    if (raiz->numClaves == 0) {
        NodoB* tmp = raiz;
        if (raiz->esHoja) {
            raiz = nullptr;
        }
        else {
            raiz = raiz->hijos[0];
        }
        delete tmp;
    }
}

// Búsqueda de una clave
NodoB* ArbolB::buscar(int clave) {
    return (raiz == nullptr) ? nullptr : raiz->buscar(clave);
}

void ArbolB::mostrarEstructura() {
    if (raiz == nullptr) {
        cout << "Árbol vacío.\n";
        return;
    }
    queue<pair<NodoB*, int>> cola;
    cola.push({ raiz, 0 });
    while (!cola.empty()) {
        auto actual = cola.front();
        NodoB* nodo = actual.first;
        int nivel = actual.second;
        cola.pop();
        cout << "Nivel [" << nivel << "]: [";
        for (int i = 0; i < nodo->numClaves; i++) {
            cout << nodo->claves[i];
            if (i < nodo->numClaves - 1) cout << " ";
        }
        cout << "] \n";
        if (!nodo->esHoja) {
            for (int i = 0; i <= nodo->numClaves; i++) {
                if (nodo->hijos[i] != nullptr) {
                    cola.push({ nodo->hijos[i], nivel + 1 });
                }
            }
        }
       
    }
    cout << endl;
}

// Recorrido Inorden
void ArbolB::recorrerInorden() {
    if (raiz != nullptr) raiz->recorrerInorden();
}

// Recorrido Preorden
void ArbolB::recorrerPreorden() {
    if (raiz != nullptr) raiz->recorrerPreorden();
}

// Recorrido Postorden
void ArbolB::recorrerPostorden() {
    if (raiz != nullptr) raiz->recorrerPostorden();
}

void ArbolB::inicializar() {
    insertar(10);
    insertar(5);
    insertar(7);
    insertar(12);
    insertar(17);
    insertar(20);
    insertar(30);
    insertar(25);
    insertar(35);
    
}
void ArbolB::menu() {
    inicializar();
    int opcion, clave;


    do {
        cout << "\n--- MENU ARBOL B ---\n";
        cout << "1. Insertar clave\n";
        cout << "2. Eliminar clave\n";
        cout << "3. Buscar clave\n";
        cout << "4. Mostrar estructura por niveles\n";
        cout << "5. Recorrido Inorden\n";
        cout << "6. Recorrido Preorden\n";
        cout << "7. Recorrido Postorden\n";
        cout << "0. Salir\n";
        opcion = validarNumero("\nElije una opcion: ");
        system("cls");

        switch (opcion) {
        case 1:
            cout << "Clave a insertar: ";
            cin >> clave;
            insertar(clave);
            break;
        case 2:
            cout << "Clave a eliminar: ";
            cin >> clave;
            eliminar(clave);
            break;
        case 3:
            cout << "Clave a buscar: ";
            cin >> clave;
            if (buscar(clave)) cout << clave << " encontrado.\n";
            else cout << clave << " no encontrado.\n";
            break;
        case 4:
            mostrarEstructura();
            
            break;
        case 5:
            cout << "Inorden: ";
            recorrerInorden();
            cout << endl;
            break;
        case 6:
            cout << "Preorden: ";
            recorrerPreorden();
            cout << endl;
            break;
        case 7:
            cout << "Postorden: ";
            recorrerPostorden();
            cout << endl;
            break;
        case 0:
            cout << "Saliendo...\n";
            break;
        default:
            cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}

