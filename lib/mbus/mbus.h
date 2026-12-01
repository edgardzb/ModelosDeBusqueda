#ifndef MBUS_H
#define MBUS_H

/*
 * Métodos de búsqueda de enteros.
 * No imprimen nada ni usan variables globales: se pueden usar solos
 * o desde hilos.
 *   arr     : arreglo de enteros
 *   n       : número de elementos
 *   buscado : valor a buscar
 *   obs     : función que se llama en cada comparación (para mostrar el
 *             progreso). Si no la necesitas, pasa NULL.
 *   ctx     : dato libre que se le pasa tal cual a obs (o NULL).
 *
 * Binaria y Saltos necesitan el arreglo ORDENADO de menor a mayor.
 */

typedef struct {
    int    posicion;       /* índice donde se encontró, -1 si no está */
    int    comparaciones;  /* cuántos elementos se revisaron */
    double tiempo;         /* segundos que tardó */
} Resultado;

/* Se llama en cada comparación: número de paso, posición y valor revisado */
typedef void (*Observador)(void *ctx, int paso, int pos, int valor);

/* Firma común de todos los métodos (útil para guardarlos en una tabla) */
typedef Resultado (*FuncBusqueda)(const int arr[], int n, int buscado,
                                  Observador obs, void *ctx);

Resultado Secuencial(const int arr[], int n, int buscado, Observador obs, void *ctx);
Resultado Binaria(const int arr[], int n, int buscado, Observador obs, void *ctx);
Resultado Saltos(const int arr[], int n, int buscado, Observador obs, void *ctx);

/* Versión corta: solo regresa la posición (-1 si no está) */
int Buscar(FuncBusqueda metodo, const int arr[], int n, int buscado);

#endif
