# mbus.h Librería de Métodos de Búsqueda

#### Creado por Alumnos de la materia de Estructura de Datos

Programa que busca un entero en una colección **de forma simultánea (un hilo por método)** y muestra la eficiencia de cada uno.

Esta librería contiene funciones para los siguientes métodos de búsqueda:

* Secuencial
* Binaria
* Saltos

Ninguna imprime nada ni usa variables globales. Todas reciben el arreglo y regresan un `Resultado` con la posición, el número de comparaciones y el tiempo.

> **Importante:** Binaria y Saltos necesitan que el arreglo esté **ordenado de menor a mayor**.

### 1. Cómo usar la librería

Incluye el encabezado en tu programa y llama al método con el arreglo, su número de elementos y el valor a buscar:

~~~c
#include <stdio.h>
#include "mbus.h"

int main(void) {
    int datos[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int n = 10;

    /* Forma corta: solo la posición */
    int pos = Buscar(Binaria, datos, n, 23);
    printf("23 está en la posición %d\n", pos);     /* 5 */

    /* Forma completa: con las métricas */
    Resultado r = Saltos(datos, n, 72, NULL, NULL);
    printf("posición %d, %d comparaciones, %.6f s\n",
           r.posicion, r.comparaciones, r.tiempo);
    return 0;
}
~~~

Al compilar hay que agregar `mbus.c` y la carpeta del encabezado:

~~~sh
gcc -Wall -Ilib/mbus ejemplo.c lib/mbus/mbus.c -o ejemplo
~~~

### 2. Funciones de `mbus.h`

| Función | Método | Complejidad (peor caso) |
|---|---|---|
| `Resultado Secuencial(arr, n, buscado, obs, ctx)` | Revisa uno por uno desde el inicio. Sirve con arreglos sin ordenar | O(n) |
| `Resultado Binaria(arr, n, buscado, obs, ctx)` | Revisa el centro y descarta la mitad en cada paso | O(log n) |
| `Resultado Saltos(arr, n, buscado, obs, ctx)` | Salta en bloques de √n y luego busca de forma lineal dentro del bloque | O(√n) |
| `int Buscar(metodo, arr, n, buscado)` | Atajo: corre el método indicado y regresa solo la posición | — |

Parámetros:

| Parámetro | Qué es |
|---|---|
| `const int arr[]` | Arreglo de enteros (no se modifica) |
| `int n` | Número de elementos |
| `int buscado` | Valor a buscar |
| `Observador obs` | Función opcional que se llama en cada comparación, para mostrar el progreso. Pasa `NULL` si no la necesitas |
| `void *ctx` | Dato libre que se le pasa tal cual a `obs`. Pasa `NULL` si no lo usas |

El `Resultado` tiene tres campos:

~~~c
typedef struct {
    int    posicion;       /* índice donde se encontró, -1 si no está */
    int    comparaciones;  /* cuántos elementos se revisaron */
    double tiempo;         /* segundos que tardó */
} Resultado;
~~~

#### Mostrar el progreso con un observador

Si quieres ver cada paso, escribe una función con esta forma y pásala como `obs`:

~~~c
void mi_paso(void *ctx, int paso, int pos, int valor) {
    printf("paso %d: posición %d → valor %d\n", paso, pos, valor);
}

Binaria(datos, n, 23, mi_paso, NULL);
~~~

### 3. Búsqueda simultánea con hilos: `hilos.h`

Busca el mismo valor con **Secuencial, Binaria y Saltos al mismo tiempo**, un hilo (`pthread`) por método:

| Función | Qué hace |
|---|---|
| `int BuscarSimultaneo(const int arr[], int n, int buscado)` | Lanza los 3 hilos, muestra el progreso paso a paso, la tabla de eficiencia y el método más eficiente. Regresa la posición, o -1 si no está |
| `void PausaPaso(int microsegundos)` | Cambia la pausa entre cada paso mostrado (por defecto 200000 = 0.2 s). Con `0` no hay animación y los tiempos son los reales |

Cómo funciona:

1. Se crea una `TareaBusqueda` por método con el arreglo, el valor buscado y la función de búsqueda.
2. Cada hilo corre su método y va mostrando cada comparación. Un **mutex** protege la pantalla para que las líneas de los hilos no se mezclen.
3. Los hilos solo **leen** el arreglo, así que todos pueden compartir el mismo sin problemas.
4. Al terminar todos (`pthread_join`), se muestra la tabla con la posición, las comparaciones y el tiempo de cada método, y se indica cuál fue el más eficiente (el de menos comparaciones).

### 4. Programa principal: `busqueda.c`

Crea una colección ordenada de 30 enteros (0, 3, 6, …, 87), pide el número a buscar y llama a `BuscarSimultaneo`.

Compilar y ejecutar:

~~~sh
gcc -Wall -pthread -Ilib/mbus -Ilib/hilos \
    busqueda.c lib/mbus/mbus.c lib/hilos/hilos.c -o busqueda
./busqueda
~~~

Ejemplo de resultado buscando el 42:

~~~text
─────────────── PROGRESO ───────────────
Saltos      paso  1  │ posicion  0 → valor  0
Binaria     paso  1  │ posicion 14 → valor 42  ✔ ¡encontrado!
Secuencial  paso  1  │ posicion  0 → valor  0
Secuencial  paso  2  │ posicion  1 → valor  3
■ Binaria terminó
Saltos      paso  2  │ posicion  5 → valor 15
...
Saltos      paso  9  │ posicion 14 → valor 42  ✔ ¡encontrado!
■ Saltos terminó
...
Secuencial  paso 15  │ posicion 14 → valor 42  ✔ ¡encontrado!
■ Secuencial terminó

  EFICIENCIA
  ┌─────────────┬──────────┬───────┬─────────┬────────────────────────────────┐
  │ Metodo      │ Posicion │ Comp. │ Tiempo  │ Comparaciones                  │
  ├─────────────┼──────────┼───────┼─────────┼────────────────────────────────┤
  │ Secuencial  │ 14       │    15 │  3.07 s │ ███████████████                │
  │ Binaria     │ 14       │     1 │  0.21 s │ █                              │
  │ Saltos      │ 14       │     9 │  1.83 s │ █████████                      │
  └─────────────┴──────────┴───────┴─────────┴────────────────────────────────┘

  🏆 El mas eficiente fue Binaria con 1 comparaciones
~~~

Si el número no está, el programa lo indica y dice qué método lo descartó más rápido.

> **Nota:** los tiempos de la tabla incluyen la pausa de la animación (0.2 s por paso), por eso son proporcionales a las comparaciones. Para medir el tiempo real de cada algoritmo, llama a `PausaPaso(0)` antes de `BuscarSimultaneo`.

### 5. Estructura de archivos

~~~text
ModelosDeBusqueda/
├── busqueda.c           Programa principal
├── README.md            Este documento
└── lib/
    ├── mbus/            Métodos de búsqueda (mbus.h, mbus.c)
    └── hilos/           Búsqueda simultánea con hilos (hilos.h, hilos.c)
~~~
