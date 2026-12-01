#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

#include "hilos.h"
#include "mbus.h"

#define NUM_HILOS   3
#define ANCHO_BARRA 30

#define RESET    "\033[0m"
#define NEGRITA  "\033[1m"
#define TENUE    "\033[2m"
#define ROJO     "\033[31m"
#define VERDE    "\033[32m"
#define AMARILLO "\033[33m"
#define MAGENTA  "\033[35m"
#define CIAN     "\033[36m"

/* --- Parámetros y métricas de cada hilo --- */
typedef struct {
    const char  *nombre;
    const char  *color;
    FuncBusqueda buscar;
    const int   *arreglo;
    int          n;
    int          buscado;
    Resultado    resultado;
} TareaBusqueda;

static int pausa_us = 200000;

/* Evita que dos hilos mezclen sus líneas al imprimir */
static pthread_mutex_t mutex_pantalla = PTHREAD_MUTEX_INITIALIZER;

void PausaPaso(int microsegundos) {
    pausa_us = (microsegundos < 0) ? 0 : microsegundos;
}

/* Observador: se llama desde mbus en cada comparación */
static void mostrar_paso(void *ctx, int paso, int pos, int valor) {
    TareaBusqueda *t = ctx;

    pthread_mutex_lock(&mutex_pantalla);
    printf("%s%-11s%s paso %2d  │ posicion %2d → valor %2d",
           t->color, t->nombre, RESET, paso, pos, valor);
    if (valor == t->buscado)
        printf("  %s%s✔ ¡encontrado!%s", VERDE, NEGRITA, RESET);
    printf("\n");
    fflush(stdout);
    pthread_mutex_unlock(&mutex_pantalla);

    if (pausa_us > 0) usleep(pausa_us);
}

/* Rutina de cada hilo (una sola, genérica) */
static void *worker(void *arg) {
    TareaBusqueda *t = arg;
    t->resultado = t->buscar(t->arreglo, t->n, t->buscado, mostrar_paso, t);

    pthread_mutex_lock(&mutex_pantalla);
    printf("%s%s■ %s terminó%s\n", t->color, NEGRITA, t->nombre, RESET);
    fflush(stdout);
    pthread_mutex_unlock(&mutex_pantalla);
    return NULL;
}

static void fila(const TareaBusqueda *t) {
    char texto_pos[16];
    if (t->resultado.posicion >= 0)
        snprintf(texto_pos, sizeof texto_pos, "%d", t->resultado.posicion);
    else
        snprintf(texto_pos, sizeof texto_pos, "no esta");

    int comp = t->resultado.comparaciones;
    printf("  │ %s%-11s%s │ %-8s │ %5d │ %5.2f s │ %s",
           t->color, t->nombre, RESET, texto_pos, comp, t->resultado.tiempo, t->color);
    for (int i = 0; i < ANCHO_BARRA; i++)
        printf(i < comp ? "█" : " ");
    printf("%s │\n", RESET);
}

static void mostrar_tabla(const TareaBusqueda tareas[]) {
    printf("\n%s  EFICIENCIA%s\n", NEGRITA, RESET);
    printf("  ┌─────────────┬──────────┬───────┬─────────┬────────────────────────────────┐\n");
    printf("  │ %sMetodo%s      │ %sPosicion%s │ %sComp.%s │ %sTiempo%s  │ %sComparaciones%s                  │\n",
           NEGRITA, RESET, NEGRITA, RESET, NEGRITA, RESET, NEGRITA, RESET, NEGRITA, RESET);
    printf("  ├─────────────┼──────────┼───────┼─────────┼────────────────────────────────┤\n");
    for (int i = 0; i < NUM_HILOS; i++)
        fila(&tareas[i]);
    printf("  └─────────────┴──────────┴───────┴─────────┴────────────────────────────────┘\n");
}

static void mostrar_ganador(const TareaBusqueda tareas[], int buscado, int posicion) {
    const TareaBusqueda *mejor = &tareas[0];
    for (int i = 1; i < NUM_HILOS; i++)
        if (tareas[i].resultado.comparaciones < mejor->resultado.comparaciones)
            mejor = &tareas[i];

    if (posicion >= 0)
        printf("\n  %s%s🏆 El mas eficiente fue %s con %d comparaciones%s\n\n",
               VERDE, NEGRITA, mejor->nombre, mejor->resultado.comparaciones, RESET);
    else
        printf("\n  %s%s✘ El %d no esta en la coleccion.%s %s%s%s fue el que lo descarto mas rapido (%d comparaciones)\n\n",
               ROJO, NEGRITA, buscado, RESET, NEGRITA, mejor->nombre, RESET,
               mejor->resultado.comparaciones);
}

int BuscarSimultaneo(const int arr[], int n, int buscado) {
    if (!arr || n <= 0) return -1;

    TareaBusqueda tareas[NUM_HILOS] = {
        { "Secuencial", CIAN,     Secuencial, arr, n, buscado, { -1, 0, 0.0 } },
        { "Binaria",    MAGENTA,  Binaria,    arr, n, buscado, { -1, 0, 0.0 } },
        { "Saltos",     AMARILLO, Saltos,     arr, n, buscado, { -1, 0, 0.0 } },
    };

    printf("\n%s─────────────── PROGRESO ───────────────%s\n", TENUE, RESET);

    pthread_t hilos[NUM_HILOS];
    int creados = 0;
    for (int i = 0; i < NUM_HILOS; i++) {
        if (pthread_create(&hilos[i], NULL, worker, &tareas[i]) != 0) {
            perror("Error al crear hilo");
            break;
        }
        creados++;
    }

    for (int i = 0; i < creados; i++)
        pthread_join(hilos[i], NULL);

    if (creados < NUM_HILOS) return -1;

    /* Si alguno lo encontró, esa es la posición */
    int posicion = -1;
    for (int i = 0; i < NUM_HILOS; i++)
        if (tareas[i].resultado.posicion >= 0)
            posicion = tareas[i].resultado.posicion;

    mostrar_tabla(tareas);
    mostrar_ganador(tareas, buscado, posicion);
    return posicion;
}
