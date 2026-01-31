#ifndef LISTA_ENLAZADA_H
#define LISTA_ENLAZADA_H

class ListaEnlazada {
private:
    // Clase Nodo que representa cada elemento en la lista
    class Nodo {
    public:
        int numero;
        Nodo* siguiente;

        // Constructor del Nodo
        Nodo(int val) : numero(val), siguiente(nullptr) {}
    };

    Nodo* cabeza; 

public:
    ListaEnlazada();
    ~ListaEnlazada();

    void insertarFinal(int valor);
    void eliminarNodo(int valor);
    void buscarElemento(int valor);
    void visualizarLista();
    void liberarLista();
    void inicializacion();
    void mostrarMenu();
};

#endif 
