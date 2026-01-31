#ifndef TABLAHASH_H
#define TABLAHASH_H

#include <string>
using namespace std;

const int TAM_TABLA = 5;

class Hash {
public:
    string clave;
    int valor;
    Hash* siguiente;
    Hash(string c, int v);
};

class TablaHash {
private:
    Hash* tabla[TAM_TABLA];
    int hash(string clave);

public:
    TablaHash();
    ~TablaHash();
    void insertar(string clave, int valor);
    bool buscar(string clave, int& valorEncontrado);
    bool eliminar(string clave);
    void mostrar();
    void incializar();
    void menuTablaHash();
};

#endif