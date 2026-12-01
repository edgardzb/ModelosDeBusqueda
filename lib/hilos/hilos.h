#ifndef HILOS_H
#define HILOS_H

/*
 * Búsqueda simultánea con hilos (pthreads).
 * Usa los métodos de lib/mbus: Secuencial, Binaria y Saltos.
 */

/* Busca "buscado" en "arr" con los 3 métodos al mismo tiempo (un hilo por
   método). Muestra el progreso paso a paso, la tabla de eficiencia y cuál
   fue el más eficiente. "arr" debe estar ordenado y no se modifica.
   Regresa la posición donde se encontró, o -1 si no está. */
int BuscarSimultaneo(const int arr[], int n, int buscado);

/* Pausa entre cada paso mostrado, en microsegundos (por defecto 200000).
   Con 0 no hay animación y los tiempos son los reales. */
void PausaPaso(int microsegundos);

#endif
