#include "napoli.h"
#include <cstdio>
#include <iostream>
#include <iomanip>

using namespace std;

/*---------------------Auxiliares Texto----------------------*/
const char* localidadToString(Localidad l) {
    const char* nombres[N_LOCALIDADES] = {
        "MOSTOLES", "ALCALA", "LEGANES", "FUENLABRADA", "GETAFE",
        "ALCORCON", "TORREJON", "PARLA", "ALCOBENDAS", "COSLADA",
        "POZUELO", "RIVAS", "VALDEMORO", "MAJADAHONDA", "ARANJUEZ",
        "ARGANDA", "BOADILLA", "PINTO", "COLMENAR", "TRES CANTOS"
    };
    if (l >= 0 && l < N_LOCALIDADES) return nombres[l];
    return "DESCONOCIDA";
}

const char* codigoToString(Codigo c) {
    const char* codigos[8] = {"NP01", "NP02", "NP03", "NP04", "NP05", "NP06", "NP07", "NP08"};
    if (c >= 0 && c < 8) return codigos[c];
    return "NP00";
}

const char* categoriaToString(Categoria cat) {
    const char* cats[4] = {"Tradicional", "Carne", "Verduras", "Quesos"};
    if (cat >= 0 && cat < 4) return cats[cat];
    return "Desconocida";
}

/*---------------------Centros-------------------------------*/
centro crearCentro(Localidad loc) {
    centro c;
    c.id_centro = 100 + rand() % 900;
    c.localidad = loc;
    return c;
}

/*-------------------Ventas----------------------------------*/
void generarFechaAleatoria(char fecha[]) {
    int diasMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int mes = 1 + rand() % 12;
    int dia = 1 + rand() % diasMes[mes - 1];
    sprintf(fecha, "%02d-%02d-2026", dia, mes);
}

venta crearVenta(int id_centro_destino) {
    venta v;
    static int contador = 10000;

    v.id_centro = id_centro_destino;
    sprintf(v.id_venta, "V%05d", contador);
    contador++;

    v.cod_pizza = static_cast<Codigo>(rand() % 8);
    v.categoria = asignarCategoria(v.cod_pizza);
    v.unidades = 1 + rand() % 20;
    generarFechaAleatoria(v.fecha_venta);

    return v;
}

Categoria asignarCategoria(Codigo c) {
    if (c == NP01 || c == NP02) return Tradicional;
    if (c == NP03 || c == NP04) return Carne;
    if (c == NP05 || c == NP06) return Verduras;
    return Quesos;
}

/*-------------------ABB-------------------------------------*/
NodoABB::NodoABB(const centro& c, NodoABB* izq, NodoABB* der) {
    datos = c;
    izquierda = izq;
    derecha = der;
}

ABB::ABB() {
    raiz = NULL;
}

ABB::~ABB() {
    destruirArbolRec(raiz);
}

void ABB::destruirArbolRec(NodoABB* &nodo) {
    if (nodo != NULL) {
        destruirArbolRec(nodo->izquierda);
        destruirArbolRec(nodo->derecha);
        nodo->datos.ventas.vaciar();
        delete nodo;
        nodo = NULL;
    }
}

bool ABB::arbolVacio() {
    return raiz == NULL;
}

void ABB::insertarCentro(const centro& c) {
    insertarCentroRec(raiz, c);
}

void ABB::insertarCentroRec(NodoABB* &nodo, const centro& c) {
    if (nodo == NULL) {
        nodo = new NodoABB(c);
    } else if (c.id_centro < nodo->datos.id_centro) {
        insertarCentroRec(nodo->izquierda, c);
    } else if (c.id_centro > nodo->datos.id_centro) {
        insertarCentroRec(nodo->derecha, c);
    }
}
bool ABB::borrarCentro(int id)
{
    return borrarCentroRec(raiz, id);
}
bool ABB::borrarCentroRec(NodoABB* &nodo, int id)
{
    if (nodo == NULL)
        return false;

    if (id < nodo->datos.id_centro)
        return borrarCentroRec(nodo->izquierda, id);

    if (id > nodo->datos.id_centro)
        return borrarCentroRec(nodo->derecha, id);

    // Caso hoja
    if (nodo->izquierda == NULL &&
        nodo->derecha == NULL)
    {
        nodo->datos.ventas.vaciar();

        delete nodo;
        nodo = NULL;

        return true;
    }

    // Caso un hijo izquierdo
    if (nodo->izquierda != NULL &&
        nodo->derecha == NULL)
    {
        NodoABB* aux = nodo;

        nodo = nodo->izquierda;

        aux->datos.ventas.vaciar();
        delete aux;

        return true;
    }

    // Caso un hijo derecho
    if (nodo->izquierda == NULL &&
        nodo->derecha != NULL)
    {
        NodoABB* aux = nodo;

        nodo = nodo->derecha;

        aux->datos.ventas.vaciar();
        delete aux;

        return true;
    }

    // Caso dos hijos
    NodoABB* padreSucesor = nodo;
    NodoABB* sucesor = nodo->derecha;

    while (sucesor->izquierda != NULL)
    {
        padreSucesor = sucesor;
        sucesor = sucesor->izquierda;
    }

    // Vaciamos las ventas del nodo que vamos a eliminar
    nodo->datos.ventas.vaciar();

    // Transferimos datos y punteros de la lista del sucesor sin duplicarlos
    nodo->datos.id_centro = sucesor->datos.id_centro;
    nodo->datos.localidad = sucesor->datos.localidad;
    nodo->datos.ventas.transferirDesde(sucesor->datos.ventas);
    // Desenganchamos el nodo sucesor del arbol sin vaciar su lista (ya transferida)
    if (padreSucesor == nodo)
        padreSucesor->derecha = sucesor->derecha;
    else
        padreSucesor->izquierda = sucesor->derecha;

    delete sucesor;
    return true;
}

void ABB::mostrarInorden() {
    mostrarInordenRec(raiz);
}

void ABB::mostrarInordenRec(NodoABB* nodo)
{
    if (nodo != NULL)
    {
        mostrarInordenRec(nodo->izquierda);
        cout << "ID: " << right << setw(3) << nodo->datos.id_centro
             << " Localidad: " << left << setw(13) << localidadToString(nodo->datos.localidad)
             << " Num ventas: " << nodo->datos.ventas.contarVentas() << endl;
        mostrarInordenRec(nodo->derecha);
    }
}

NodoABB* ABB::buscarCentro(int id) {
    return buscarCentroRec(raiz, id);
}

NodoABB* ABB::buscarCentroRec(NodoABB* nodo, int id) {
    if (nodo == NULL) return NULL;
    if (id == nodo->datos.id_centro) return nodo;
    if (id < nodo->datos.id_centro) return buscarCentroRec(nodo->izquierda, id);
    return buscarCentroRec(nodo->derecha, id);
}

void ABB::obtenerIds(int ids[], int& total) {
    total = 0;
    obtenerIdsRec(raiz, ids, total);
}

void ABB::obtenerIdsRec(NodoABB* nodo, int ids[], int& indice) {
    if (nodo != NULL) {
        obtenerIdsRec(nodo->izquierda, ids, indice);
        ids[indice] = nodo->datos.id_centro;
        indice++;
        obtenerIdsRec(nodo->derecha, ids, indice);
    }
}
bool ABB::insertarVentaEnCentro(int id_centro, venta v)
{
    NodoABB* nodo = buscarCentro(id_centro);
    if (nodo == NULL) return false;
    nodo->datos.ventas.insertarNodo(v);
    return true;
}

void ABB::mostrarResumen()
{
    mostrarInordenRec(raiz);
}
bool ABB::mostrarVentasCentro(int id)
{
    NodoABB* nodo = buscarCentro(id);
    if (nodo == NULL) return false;

    cout << "\nCENTRO " << nodo->datos.id_centro
         << " - " << localidadToString(nodo->datos.localidad) << endl;
    nodo->datos.ventas.mostrarVentas();
    return true;
}
bool ABB::buscarVentaGlobal(const char id_venta[], venta& encontrada, Localidad& locCentro)
{
    return buscarVentaRec(raiz, id_venta, encontrada, locCentro);
}

bool ABB::buscarVentaRec(NodoABB* nodo, const char id_venta[], venta& encontrada, Localidad& locCentro)
{
    if (nodo == NULL) return false;

    if (nodo->datos.ventas.buscarVenta(id_venta, encontrada))
    {
        locCentro = nodo->datos.localidad;
        return true;
    }

    if (buscarVentaRec(nodo->izquierda, id_venta, encontrada, locCentro))
    {
        return true;
    }

    return buscarVentaRec(nodo->derecha, id_venta, encontrada, locCentro);
}

bool ABB::eliminarVentaEnCentro(int id_centro, char id_venta[]){
    NodoABB* aux = buscarCentro(id_centro);
    if(aux == NULL){return false;}
    return aux->datos.ventas.eliminarVenta(id_venta);

}

bool ABB::trasladarVentaCentro(char id_venta[], int id_centro){
    venta encontrada;
    Localidad locCentro;
    NodoABB* aux;
    int id_centroOrigen;

    if(!buscarVentaGlobal(id_venta, encontrada,locCentro)){
        cout<< "No existe ese id_venta"<< endl;
        return false;
    }

    aux=buscarCentro(id_centro);

    if(aux == NULL){
        cout << "El centro destino no existe" << endl;
        return false;
    }

    if(encontrada.id_centro==id_centro){
        cout << "Error: El centro origen y destino son el mismo"<<endl;
        return false;
    }

    id_centroOrigen = encontrada.id_centro;
    encontrada.id_centro= id_centro;
    aux->datos.ventas.insertarNodo(encontrada);
    eliminarVentaEnCentro(id_centroOrigen, id_venta);
    cout << "Venta " << id_venta <<" Trasladada del centro "<< id_centroOrigen;
    cout << " al centro " << id_centro << endl;

    return true;
}
void ABB::mostrarEstadisticasRec(NodoABB* nodo, int unidadesPorPizza[],
                                 int& maxUnidadesCentro, int& idMejorCentro,
                                 Localidad& locMejorCentro, int& totalVentasGlobal)
{
    if (nodo != NULL)
    {
        mostrarEstadisticasRec(nodo->izquierda, unidadesPorPizza,
                               maxUnidadesCentro, idMejorCentro,
                               locMejorCentro, totalVentasGlobal);

        int numVentas = 0;
        int totalUnidades = 0;
        nodo->datos.ventas.acumularEstadisticas(numVentas, totalUnidades, unidadesPorPizza);

        cout << left << setw(12) << nodo->datos.id_centro
             << setw(16) << localidadToString(nodo->datos.localidad)
             << setw(12) << numVentas
             << totalUnidades << endl;

        totalVentasGlobal += numVentas;

        if (totalUnidades > maxUnidadesCentro)
        {
            maxUnidadesCentro = totalUnidades;
            idMejorCentro = nodo->datos.id_centro;
            locMejorCentro = nodo->datos.localidad;
        }

        mostrarEstadisticasRec(nodo->derecha, unidadesPorPizza,
                               maxUnidadesCentro, idMejorCentro,
                               locMejorCentro, totalVentasGlobal);
    }
}

void ABB::mostrarEstadisticas()
{
    if (arbolVacio())
    {
        cout << "\nEl arbol esta vacio. No hay centros ni ventas registradas." << endl;
        return;
    }

    int unidadesPorPizza[8] = {0};
    int maxUnidadesCentro = -1;
    int idMejorCentro = -1;
    Localidad locMejorCentro = Mostoles;
    int totalVentasGlobal = 0;

    cout << "\n--- ESTADISTICAS POR CENTRO ---" << endl;
    cout << left << setw(12) << "Centro"
         << setw(16) << "Localidad"
         << setw(12) << "Ventas"
         << "Pizzas vendidas" << endl;
    cout << "-------------------------------------------------------" << endl;

    mostrarEstadisticasRec(raiz, unidadesPorPizza,
                           maxUnidadesCentro, idMejorCentro,
                           locMejorCentro, totalVentasGlobal);

    cout << "-------------------------------------------------------" << endl;

    if (totalVentasGlobal == 0)
    {
        cout << "Total de ventas: 0 | Total de pizzas vendidas: 0" << endl;
        cout << "No hay ventas registradas para determinar la pizza ni el centro con mas ventas." << endl;
        return;
    }

    int idxMejorPizza = 0;
    for (int i = 1; i < 8; ++i)
    {
        if (unidadesPorPizza[i] > unidadesPorPizza[idxMejorPizza])
        {
            idxMejorPizza = i;
        }
    }

    cout << "Pizza mas vendida  : " << codigoToString(static_cast<Codigo>(idxMejorPizza))
         << " (" << categoriaToString(asignarCategoria(static_cast<Codigo>(idxMejorPizza))) << ")"
         << " con " << unidadesPorPizza[idxMejorPizza] << " unidades." << endl;

    cout << "Centro lider       : Centro " << idMejorCentro
         << " (" << localidadToString(locMejorCentro) << ")"
         << " con " << maxUnidadesCentro << " pizzas vendidas." << endl;
}




/*-------------------Listas----------------------------------*/
lista::~lista() {
    vaciar();
}

void lista::vaciar() {
    NodoLista* aux;
    while (cabeza != NULL) {
        aux = cabeza;
        cabeza = cabeza->siguiente;
        delete aux;
    }
    final = NULL;
    actual = NULL;
}
void lista::transferirDesde(lista& otra)
{
    cabeza = otra.cabeza;
    final = otra.final;
    actual = otra.actual;

    otra.cabeza = NULL;
    otra.final = NULL;
    otra.actual = NULL;
}

void lista::insertarNodo(venta v) {
    NodoLista* aux = new NodoLista(v);
    if (listaVacia()) {
        cabeza = aux;
        final = aux;
    } else {
        final->siguiente = aux;
        final = aux;
    }
}

bool lista::listaVacia() {
    return (cabeza == NULL);
}

void lista::esCabeza() {
    actual = cabeza;
}

void lista::esFinal() {
    actual = final;
}

void lista::esSiguiente() {
    if (actual != NULL) actual = actual->siguiente;
}

bool lista::esActual() {
    return (actual != NULL);
}

venta lista::valorActual() {
    return actual->valor;
}
int lista::contarVentas()
{
    int contador = 0;
    NodoLista* aux = cabeza;
    while (aux != NULL)
    {
        contador++;
        aux = aux->siguiente;
    }
    return contador;
}
void lista::mostrarVentas()
{
    if (listaVacia())
    {
        cout << "Este centro no tiene ventas registradas." << endl;
        return;
    }

    cout << left << setw(10) << "Venta"
         << setw(8) << "Pizza"
         << setw(14) << "Categoria"
         << setw(10) << "Unidades"
         << "Fecha" << endl;
    cout << "----------------------------------------------------" << endl;

    NodoLista* aux = cabeza;
    while (aux != NULL)
    {
        cout << left << setw(10) << aux->valor.id_venta
             << setw(8) << codigoToString(aux->valor.cod_pizza)
             << setw(14) << categoriaToString(aux->valor.categoria)
             << setw(10) << aux->valor.unidades
             << aux->valor.fecha_venta << endl;
        aux = aux->siguiente;
    }
}
bool lista::buscarVenta(const char id_venta[], venta& encontrada)
{
    NodoLista* aux = cabeza;
    while (aux != NULL)
    {
        if (strcmp(aux->valor.id_venta, id_venta) == 0)
        {
            encontrada = aux->valor;
            return true;
        }
        aux = aux->siguiente;
    }
    return false;
}
bool lista::eliminarVenta(char id_venta[]){
    if(!listaVacia()){
            actual = cabeza;
            NodoLista* anterior = NULL;
            bool encontrada = false;
            while(actual!= NULL && !encontrada){
                if(strcmp(id_venta,actual->valor.id_venta)==0){
                    encontrada = true;
                    }
                else{
                    anterior = actual;
                    actual = actual->siguiente;
                }
            }
            if(encontrada){
                if(cabeza==final){
                    cabeza = NULL;
                    final = NULL;
                }
                else if(actual==cabeza){
                        cabeza= cabeza->siguiente;
                    }
                else {
                    anterior->siguiente = actual->siguiente;
                }
                if(actual==final){final=anterior;}
                delete actual;
                }
            return encontrada;
    }

    return false;
}
void lista::acumularEstadisticas(int& numVentas, int& totalUnidades, int unidadesPorPizza[])
{
    numVentas = 0;
    totalUnidades = 0;
    NodoLista* aux = cabeza;

    while (aux != NULL)
    {
        numVentas++;
        totalUnidades += aux->valor.unidades;
        unidadesPorPizza[aux->valor.cod_pizza] += aux->valor.unidades;
        aux = aux->siguiente;
    }
}

