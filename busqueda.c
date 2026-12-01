/*
 * busqueda.c - Búsqueda de enteros con hilos.
 * Busca un entero en una colección de forma simultánea (un hilo por método)
 * con Secuencial, Binaria y Saltos, y muestra la eficiencia de cada uno.
 *
 * Compilar:  gcc -Wall -pthread -Ilib/mbus -Ilib/hilos \
 *              busqueda.c lib/mbus/mbus.c lib/hilos/hilos.c -o busqueda
 * Ejecutar:  ./busqueda
 */
#include <stdio.h>

#include "hilos.h"

#define N 30

#define RESET   "\033[0m"
#define NEGRITA "\033[1m"
#define CIAN    "\033[36m"

int main(void) {
    int coleccion[N];
    int buscado;

    printf("\n%s%s  ╔══════════════════════════════════════╗%s\n", NEGRITA, CIAN, RESET);
    printf("%s%s  ║   BUSQUEDA DE ENTEROS CON HILOS 🔍   ║%s\n", NEGRITA, CIAN, RESET);
    printf("%s%s  ╚══════════════════════════════════════╝%s\n\n", NEGRITA, CIAN, RESET);

    /* Colección ordenada: 0, 3, 6, 9, ... */
    printf("  %sColeccion:%s ", NEGRITA, RESET);
    for (int i = 0; i < N; i++) {
        coleccion[i] = i * 3;
        printf("%d ", coleccion[i]);
    }

    printf("\n\n  %sNumero a buscar:%s ", NEGRITA, RESET);
    if (scanf("%d", &buscado) != 1) {
        printf("Entrada no valida\n");
        return 1;
    }

    BuscarSimultaneo(coleccion, N, buscado);
    return 0;
}
