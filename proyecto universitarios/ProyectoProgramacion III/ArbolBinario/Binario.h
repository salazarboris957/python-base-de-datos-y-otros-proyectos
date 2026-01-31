#ifndef ARBOLBINARIO_H
#define ARBOLBINARIO_H

#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <string>
#include <stdlib.h>

using namespace std;

class Binario {
public:
    int dato;
    Binario* der;
    Binario* izq;
    Binario* padre;

    Binario(int n, Binario* p) : dato(n), der(nullptr), izq(nullptr), padre(p) {}
};

class AsciiNode {
public:
    vector<string> lines;
    int ancho;
    int alto;
    int medio;

    AsciiNode() : ancho(0), alto(0), medio(0) {}
    AsciiNode(vector<string> l, int a, int h, int m) : lines(l), ancho(a), alto(h), medio(m) {}
};

class ArbolBinario {
private:
    Binario* arbol;

    // Métodos auxiliares
    Binario* crearNodo(int n, Binario* padre);
    void insertarNodo(Binario*& arbol, int n, Binario* padre);
    AsciiNode* buildAsciiTree(Binario* nodo);
    void eliminar(Binario*& arbol, int n);
    void eliminarNodo(Binario* nodoEliminar);
    Binario* minimo(Binario* arbol);
    void remplazar(Binario* arbol, Binario* nuevoNodo);
    void destruirNodo(Binario* nodo);
    bool busqueda(Binario* arbol, int n);
    void preOrden(Binario* arbol);
    void inOrden(Binario* arbol);
    void posOrden(Binario* arbol);

public:
    ArbolBinario() : arbol(nullptr) {}
    ~ArbolBinario();

    // Métodos públicos
    void insertar(int n);
    void mostrarArbol();
    void eliminarNodo(int n);
    bool buscar(int n);
    void recorrerPreOrden();
    void recorrerInOrden();
    void recorrerPosOrden();
    void inicializar();
    void menu();
};

#endif // ARBOLBINARIO_H