#include "../Pila/Pila.h"
#include "../main/Validacion.h";
Pila::Pila()
{
    raiz = NULL;
}

void Pila::insertar(int x)
{
    Nodo* nuevo;
    nuevo = new Nodo();
    nuevo->info = x;
    if (raiz == NULL)
    {
        raiz = nuevo;
        nuevo->sig = NULL;
    }
    else
    {
        nuevo->sig = raiz;
        raiz = nuevo;
    }
}

void Pila::imprimir()
{
    Nodo* reco = raiz;
    cout << "Listado de todos los elementos de la pila.\n\n";
    while (reco != NULL)
    {
        cout << reco->info << " -> ";
        reco = reco->sig;
    }
    cout << "NULL" << endl;
    cout << "\n";
}

int Pila::extraer()
{
    if (raiz != NULL)
    {
        int informacion = raiz->info;
        Nodo* bor = raiz;
        raiz = raiz->sig;
        delete bor;
        return informacion;
    }
    else
    {
        return -1;
    }
}

Pila::~Pila()
{
    Nodo* reco = raiz;
    Nodo* bor;
    while (reco != NULL)
    {
        bor = reco;
        reco = reco->sig;
        delete bor;
    }
}

void Pila::inicializar() {
    insertar(2); // Primero en entrar, Ultimo en Salir
    insertar(5);
    insertar(8);
    insertar(14);
    insertar(21);
    insertar(31);
}

void Pila::menuPila() {
    inicializar();

    int opcion = 0;
    int elemento = 0;
    do {
        system("cls");
        cout << "Menu Pila" << endl;
        cout << "1. Insertar" << endl;
        cout << "2. Extraer" << endl;
        cout << "3. Imprimir" << endl;
        cout << "4. Volver" << endl;
        opcion = validarNumero("\nElije una opcion: ");
        system("cls");

            switch (opcion) {
            case 1:
                int valor;
                cout << "Ingresa números para insertar (0 para salir):\n";
                while (true) {
                    cout << "\nIngrese Número: ";
                    cin >> valor;
                    if (valor == 0) {
                        system("cls");
                        break;
                    }
                    else {
                        insertar(valor);
                        cout << "\n"; imprimir();
                    }
                }
                break;
            case 2:
                cout << "Extraer" << endl;
                cout << "Extraemos elemento de la Pila: " << extraer() << "\n";
                system("pause");
                system("cls");
                break;
            case 3:
                imprimir();
                system("pause");
                system("cls");
                break;
            default:
                cout << "Opción no válida.\n";
                break;
            }
        

    } while (opcion != 4);

}