#include <stdio.h>
#include <time.h>
#include "mbus.h"

static double get_time_seconds(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

/* Cuenta una comparación y avisa al observador (si hay) */
static void revisar(Resultado *r, const int arr[], int pos, Observador obs, void *ctx) {
    r->comparaciones++;
    if (obs) obs(ctx, r->comparaciones, pos, arr[pos]);
}

/* ---------- Secuencial ---------- */
Resultado Secuencial(const int arr[], int n, int buscado, Observador obs, void *ctx) {
    Resultado r = { -1, 0, 0.0 };
    double t0 = get_time_seconds();

    for (int i = 0; i < n; i++) {
        revisar(&r, arr, i, obs, ctx);
        if (arr[i] == buscado) {
            r.posicion = i;
            break;
        }
    }

    r.tiempo = get_time_seconds() - t0;
    return r;
}

/* ---------- Binaria ---------- */
Resultado Binaria(const int arr[], int n, int buscado, Observador obs, void *ctx) {
    Resultado r = { -1, 0, 0.0 };
    double t0 = get_time_seconds();
    int izq = 0, der = n - 1;

    while (izq <= der) {
        int mid = izq + (der - izq) / 2;
        revisar(&r, arr, mid, obs, ctx);
        if (arr[mid] == buscado) {
            r.posicion = mid;
            break;
        }
        if (arr[mid] < buscado) izq = mid + 1;
        else                    der = mid - 1;
    }

    r.tiempo = get_time_seconds() - t0;
    return r;
}

/* ---------- Saltos ---------- */
/* Tamaño de salto óptimo: raíz cuadrada de n (sin usar math.h) */
static int tamano_salto(int n) {
    int s = 1;
    while ((s + 1) * (s + 1) <= n) s++;
    return s;
}

Resultado Saltos(const int arr[], int n, int buscado, Observador obs, void *ctx) {
    Resultado r = { -1, 0, 0.0 };
    double t0 = get_time_seconds();
    int salto = tamano_salto(n);
    int anterior = 0, i = 0;

    /* 1) Saltar de bloque en bloque hasta llegar o pasarse */
    while (i < n) {
        revisar(&r, arr, i, obs, ctx);
        if (arr[i] >= buscado) break;
        anterior = i;
        i += salto;
    }

    /* 2) Búsqueda lineal dentro del bloque [anterior, i] */
    int hasta = (i < n) ? i : n - 1;
    for (int j = anterior; j <= hasta; j++) {
        if (j == i) {                    /* ese ya se revisó al saltar */
            if (arr[j] == buscado) r.posicion = j;
            break;
        }
        revisar(&r, arr, j, obs, ctx);
        if (arr[j] == buscado) {
            r.posicion = j;
            break;
        }
        if (arr[j] > buscado) break;
    }

    r.tiempo = get_time_seconds() - t0;
    return r;
}

/* ---------- Atajo ---------- */
int Buscar(FuncBusqueda metodo, const int arr[], int n, int buscado) {
    if (!metodo || !arr || n <= 0) return -1;
    return metodo(arr, n, buscado, NULL, NULL).posicion;
}
