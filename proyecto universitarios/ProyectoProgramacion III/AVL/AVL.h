#ifndef AVL_H
#define AVL_H

#include <string>

class Nodo {
public:
    int valor;
    Nodo* izquierdo;
    Nodo* derecho;
    int altura;

    Nodo(int v);
};

class AVL {
private:
    Nodo* raiz;

    int altura(Nodo* n);
    void actualizarAltura(Nodo* n);
    int balance(Nodo* n);

    Nodo* rotarIzq(Nodo* x);
    Nodo* rotarDer(Nodo* y);

    Nodo* insertar(Nodo* nodo, int valor);
    Nodo* eliminar(Nodo* nodo, int valor);
    Nodo* minValorNodo(Nodo* nodo);

    bool buscar(Nodo* nodo, int valor);
    void imprimirArbol(Nodo* nodo);
    void destruir(Nodo* nodo);

    void recorrerInorden(Nodo* nodo);
    void recorrerPreorden(Nodo* nodo);
    void recorrerPostorden(Nodo* nodo);

public:
    AVL();
    ~AVL();

    void insertar(int valor);
    void eliminar(int valor);
    bool buscar(int valor);
    void mostrar();
    void recorrerInorden();
    void recorrerPreorden();
    void recorrerPostorden();
    void inicializar();
    void mostrarMenu();
};

#endif
