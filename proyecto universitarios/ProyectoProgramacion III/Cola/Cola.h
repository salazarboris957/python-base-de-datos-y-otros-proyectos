#ifndef COLA_H
#define COLA_H

#include <iostream>
using namespace std;

class Cola {
private:
    class Nodo {
    public:
        int info;
        Nodo* sig;
    };
    Nodo* raiz;
    Nodo* fondo;

public:
    Cola();
    ~Cola();
    void insertar(int x);
    int extraer();
    void imprimir();
    bool vacia();
    void inicializar();
    void menuCola();  
};

#endif
