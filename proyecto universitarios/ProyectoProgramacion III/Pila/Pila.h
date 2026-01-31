#ifndef PILA_H
#define PILA_H

#include <iostream>
using namespace std;

class Pila {
private:
    class Nodo {
    public:
        int info;
        Nodo* sig;
    };

    Nodo* raiz;
public:
    Pila();
    ~Pila();
    void insertar(int x);
    int extraer();
    void imprimir();
    void inicializar();
    void menuPila();  
};

#endif // PILA_H
