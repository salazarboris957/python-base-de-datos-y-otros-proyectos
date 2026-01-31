#ifndef ARBOLB_H
#define ARBOLB_H

#include <iostream>
#include <queue>
#include <utility>

class NodoB {
    int* claves;
    int grado;
    NodoB** hijos;
    int numClaves;
    bool esHoja;

public:
    NodoB(int _grado, bool _esHoja);
    ~NodoB();

    void recorrerInorden();
    void recorrerPreorden();
    void recorrerPostorden();
    NodoB* buscar(int clave);
    void insertarNoLleno(int clave);
    void dividirHijo(int i, NodoB* y);
    void eliminar(int clave);
    int encontrarClave(int clave);
    void eliminarDeHoja(int idx);
    void eliminarDeNoHoja(int idx);
    int obtenerPredecesor(int idx);
    int obtenerSucesor(int idx);
    void llenarHijo(int idx);
    void tomarClaveAnterior(int idx);
    void tomarClaveSiguiente(int idx);
    void fusionar(int idx);

    friend class ArbolB;
};

class ArbolB {
    NodoB* raiz;
    int grado;

public:
    ArbolB(int _grado);
    ~ArbolB();

    void recorrerInorden();
    void recorrerPreorden();
    void recorrerPostorden();
    NodoB* buscar(int clave);
    void insertar(int clave);
    void eliminar(int clave);
    void mostrarEstructura();
    void inicializar();
    void menu();
};

#endif // ARBOLB_H