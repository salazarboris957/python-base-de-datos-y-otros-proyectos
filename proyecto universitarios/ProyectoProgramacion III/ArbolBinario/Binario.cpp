#include "../ArbolBinario/Binario.h"
#include "../main/Validacion.h"

ArbolBinario::~ArbolBinario() {
    // Destructor 
}

Binario* ArbolBinario::crearNodo(int n, Binario* padre) {
    return new Binario(n, padre);
}

void ArbolBinario::insertar(int n) {
    insertarNodo(arbol, n, nullptr);
}

void ArbolBinario::insertarNodo(Binario*& arbol, int n, Binario* padre) {
    if (arbol == nullptr) {
        arbol = crearNodo(n, padre);
    }
    else {
        if (n < arbol->dato)
            insertarNodo(arbol->izq, n, arbol);
        else if (n > arbol->dato)
            insertarNodo(arbol->der, n, arbol);
        else
            cout << "El valor ya existe en el arbol.\n";
    }
}

AsciiNode* ArbolBinario::buildAsciiTree(Binario* nodo) {
    if (!nodo) return new AsciiNode();

    stringstream ss;
    ss << nodo->dato;
    string valor = ss.str();
    int ancho_valor = valor.length();

    AsciiNode* izq = buildAsciiTree(nodo->izq);
    AsciiNode* der = buildAsciiTree(nodo->der);

    int izq_ancho = izq ? izq->ancho : 0;
    int der_ancho = der ? der->ancho : 0;

    int ancho_total = izq_ancho + ancho_valor + der_ancho;
    int medio = izq_ancho + ancho_valor / 2;

    vector<string> lineas;
    string linea1(ancho_total, ' ');
    string linea2(ancho_total, ' ');

    linea1.replace(izq_ancho, ancho_valor, valor);

    if (nodo->izq) {
        int izq_m = izq->medio;
        int fin = izq_ancho - 1;
        if (fin >= 0 && fin < (int)linea2.size())
            linea2[fin] = '/';
        for (int i = izq_m + 1; i < fin; ++i)
            if (i >= 0 && i < (int)linea2.size())
                linea2[i] = '_';
    }

    if (nodo->der) {
        int der_m = der->medio + izq_ancho + ancho_valor;
        int inicio = izq_ancho + ancho_valor;
        if (inicio >= 0 && inicio < (int)linea2.size())
            linea2[inicio] = '\\';
        for (int i = inicio + 1; i < der_m; ++i)
            if (i >= 0 && i < (int)linea2.size())
                linea2[i] = '_';
    }

    lineas.push_back(linea1);
    if (nodo->izq || nodo->der)
        lineas.push_back(linea2);

    int altura_max = max(izq ? izq->alto : 0, der ? der->alto : 0);
    for (int i = 0; i < altura_max; ++i) {
        string izq_line = (i < (izq ? izq->alto : 0)) ? izq->lines[i] : string(izq_ancho, ' ');
        string der_line = (i < (der ? der->alto : 0)) ? der->lines[i] : string(der_ancho, ' ');
        lineas.push_back(izq_line + string(ancho_valor, ' ') + der_line);
    }

    AsciiNode* resultado = new AsciiNode(lineas, (int)lineas[0].length(), (int)lineas.size(), medio);
    delete izq;
    delete der;
    return resultado;
}

void ArbolBinario::mostrarArbol() {
    if (!arbol) {
        cout << "El arbol esta vacio.\n";
        return;
    }

    AsciiNode* ascii = buildAsciiTree(arbol);
    for (const string& linea : ascii->lines) {
        cout << linea << endl;
    }
    delete ascii;
}

void ArbolBinario::eliminarNodo(int n) {
    eliminar(arbol, n);
}

void ArbolBinario::eliminar(Binario*& arbol, int n) {
    if (!arbol) return;

    if (n < arbol->dato) {
        eliminar(arbol->izq, n);
    }
    else if (n > arbol->dato) {
        eliminar(arbol->der, n);
    }
    else {
        eliminarNodo(arbol);
    }
}

Binario* ArbolBinario::minimo(Binario* arbol) {
    if (!arbol) return nullptr;
    if (arbol->izq)
        return minimo(arbol->izq);
    else
        return arbol;
}

void ArbolBinario::remplazar(Binario* arbol, Binario* nuevoNodo) {
    if (arbol->padre) {
        if (arbol == arbol->padre->izq) {
            arbol->padre->izq = nuevoNodo;
        }
        else {
            arbol->padre->der = nuevoNodo;
        }
    }
    else {
        this->arbol = nuevoNodo;
    }

    if (nuevoNodo) {
        nuevoNodo->padre = arbol->padre;
    }
}

void ArbolBinario::eliminarNodo(Binario* nodoEliminar) {
    if (nodoEliminar->izq && nodoEliminar->der) {
        Binario* menor = minimo(nodoEliminar->der);
        nodoEliminar->dato = menor->dato;
        eliminarNodo(menor);
    }
    else if (nodoEliminar->izq) {
        remplazar(nodoEliminar, nodoEliminar->izq);
        destruirNodo(nodoEliminar);
    }
    else if (nodoEliminar->der) {
        remplazar(nodoEliminar, nodoEliminar->der);
        destruirNodo(nodoEliminar);
    }
    else {
        remplazar(nodoEliminar, nullptr);
        destruirNodo(nodoEliminar);
    }
}

void ArbolBinario::destruirNodo(Binario* nodo) {
    nodo->izq = nullptr;
    nodo->der = nullptr;
    delete nodo;
}

bool ArbolBinario::buscar(int n) {
    return busqueda(arbol, n);
}

bool ArbolBinario::busqueda(Binario* arbol, int n) {
    if (arbol == nullptr) {
        return false;
    }
    else if (arbol->dato == n) {
        return true;
    }
    else if (n < arbol->dato) {
        return busqueda(arbol->izq, n);
    }
    else {
        return busqueda(arbol->der, n);
    }
}

void ArbolBinario::recorrerPreOrden() {
    preOrden(arbol);
    cout << endl;
}

void ArbolBinario::preOrden(Binario* arbol) {
    if (arbol == nullptr) {
        return;
    }
    else {
        cout << arbol->dato << " - ";
        preOrden(arbol->izq);
        preOrden(arbol->der);
    }
}

void ArbolBinario::recorrerInOrden() {
    inOrden(arbol);
    cout << endl;
}

void ArbolBinario::inOrden(Binario* arbol) {
    if (arbol == nullptr) {
        return;
    }
    else {
        inOrden(arbol->izq);
        cout << arbol->dato << " - ";
        inOrden(arbol->der);
    }
}

void ArbolBinario::recorrerPosOrden() {
    posOrden(arbol);
    cout << endl;
}

void ArbolBinario::posOrden(Binario* arbol) {
    if (arbol == nullptr) {
        return;
    }
    else {
        posOrden(arbol->izq);
        posOrden(arbol->der);
        cout << arbol->dato << " - ";
    }
}
void ArbolBinario::inicializar(){
    insertar(5);
    insertar(2);
    insertar(6);
    insertar(1);
    insertar(4);
    insertar(8);
    insertar(3);
    insertar(7);
    insertar(9);
}

void ArbolBinario::menu() {
    inicializar();
    int dato, opcion;

    do {
        cout << "\t    MENU:" << endl;
        cout << "=================================" << endl;
        cout << "1. Insertar un nuevo nodo" << endl;
        cout << "2. Mostrar arbol graficamente" << endl;
        cout << "3. Eliminar un nodo del arbol" << endl;
        cout << "4. Buscar un elemento en el arbol" << endl;
        cout << "5. Recorrer el arbol en PreOrden" << endl;
        cout << "6. Recorrer el arbol en InOrden" << endl;
        cout << "7. Recorrer el arbol en PosOrden" << endl;
        cout << "8. Salir" << endl;
        opcion = validarNumero("\nElije una opcion: ");
        system("cls");

        switch (opcion) {
        case 1:
            cout << "Ingresa números para insertar (0 para salir):\n";
            while (true) {
                cout << "\nIngrese Número: ";
                cin >> dato;
                if (dato == 0) {
                    system("cls");
                    break;
                }
                else {
                    insertar(dato);
                    cout << "\n"; mostrarArbol();
                }
            }
            break;
        case 2:
            cout << "\nMostrando arbol:\n\n";
            mostrarArbol();
            cout << "\n";
            system("pause");
            system("cls");
            break;
        case 3:
            cout << "\nDigite el numero a eliminar: ";
            cin >> dato;
            eliminarNodo(dato);
            cout << "\n";
            system("pause");
            break;
        case 4:
            cout << "\nDigite el elemento a buscar: ";
            cin >> dato;
            if (buscar(dato)) {
                cout << "\nElemento " << dato << " encontrado!\n";
            }
            else {
                cout << "\nElemento no encontrado\n";
            }
            cout << "\n";
            system("pause");
            break;
        case 5:
            cout << "\nRecorrido PreOrden:\n";
            recorrerPreOrden();
            cout << "\n";
            system("pause");
            break;
        case 6:
            cout << "\nRecorrido InOrden:\n";
            recorrerInOrden();
            cout << "\n";
            system("pause");
            break;
        case 7:
            cout << "\nRecorrido PosOrden:\n";
            recorrerPosOrden();
            cout << "\n";
            system("pause");
            break;
        }
        system("cls");
    } while (opcion != 8);
}