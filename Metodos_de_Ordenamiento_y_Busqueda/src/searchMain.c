#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "mord.h"
#include "search.h"
#include "simdata.h"

#ifdef _WIN32
#include <windows.h>
double obtener_tiempo_seg(void) {
    LARGE_INTEGER freq, contador;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&contador);
    return (double)contador.QuadPart / (double)freq.QuadPart;
}
#else
#include <time.h>
double obtener_tiempo_seg(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}
#endif

// Estructuras para pasar parámetros y recoger resultados de cada hilo
typedef struct {
    const char *nombre;
    int *arreglo;
    int n;
    void (*metodo)(int[], int);
    double tiempo;
} TareaOrdenamiento;

typedef struct {
    const char *nombre;
    int *arreglo;
    int n;
    int clave;
    int (*metodo)(int[], int, int);
    int apariciones;
    double tiempo;
} TareaBusqueda;

void* hilo_ordenamiento(void *arg) {
    TareaOrdenamiento *t = (TareaOrdenamiento *)arg;
    double inicio = obtener_tiempo_seg();
    t->metodo(t->arreglo, t->n);
    t->tiempo = obtener_tiempo_seg() - inicio;
    return NULL;
}

void* hilo_busqueda(void *arg) {
    TareaBusqueda *t = (TareaBusqueda *)arg;
    double inicio = obtener_tiempo_seg();
    t->apariciones = t->metodo(t->arreglo, t->n, t->clave);
    t->tiempo = obtener_tiempo_seg() - inicio;
    return NULL;
}

int main(void) {
    const int N = 30000;
    const int MAX_VAL = 5000; // Rango moderado para que haya varios números repetidos

    int *base = generar_arreglo_aleatorio(N, MAX_VAL);
    if (!base) {
        printf("Error al asignar memoria.\n");
        return 1;
    }

    // ====================================================
    // FASE 1: CARRERA DE MÉTODOS DE ORDENAMIENTO (5 HILOS)
    // ====================================================
    int *copias_ord[5];
    for (int i = 0; i < 5; i++) {
        copias_ord[i] = malloc(N * sizeof(int));
        memcpy(copias_ord[i], base, N * sizeof(int));
    }

    TareaOrdenamiento tareas_ord[5] = {
        {"Seleccion", copias_ord[0], N, Seleccion, 0.0},
        {"Burbuja",   copias_ord[1], N, Burbuja,   0.0},
        {"Insercion", copias_ord[2], N, Insercion, 0.0},
        {"Quicksort", copias_ord[3], N, Quicksort, 0.0},
        {"RadixSort", copias_ord[4], N, RadixSort, 0.0}
    };

    pthread_t hilos_ord[5];
    iniciar_pantalla_progreso("=== FASE 1: ORDENANDO ARREGLO CONCURRENTEMENTE ===", 5);

    for (int i = 0; i < 5; i++) {
        pthread_create(&hilos_ord[i], NULL, hilo_ordenamiento, &tareas_ord[i]);
    }
    for (int i = 0; i < 5; i++) {
        pthread_join(hilos_ord[i], NULL);
    }

    finalizar_pantalla_progreso(5);

    printf("--- RESULTADOS DE ORDENAMIENTO (%d elementos) ---\n", N);
    for (int i = 0; i < 5; i++) {
        printf("%-12s : %.6f segundos\n", tareas_ord[i].nombre, tareas_ord[i].tiempo);
    }

    // ====================================================
    // FASE 2: CARRERA DE MÉTODOS DE BÚSQUEDA (3 HILOS)
    // ====================================================
    int clave;
    printf("\nIngresa el numero clave a buscar (entre 0 y %d): ", MAX_VAL);
    if (scanf("%d", &clave) != 1) {
        printf("Entrada invalida.\n");
        return 1;
    }

    // Usamos el arreglo ya ordenado por Quicksort (copias_ord[3])
    int *arreglo_ordenado = copias_ord[3];

    TareaBusqueda tareas_busq[3] = {
        {"Secuencial",    arreglo_ordenado, N, clave, BusquedaSecuencial,    0, 0.0},
        {"Binaria",       arreglo_ordenado, N, clave, BusquedaBinaria,       0, 0.0},
        {"Interpolacion", arreglo_ordenado, N, clave, BusquedaInterpolacion, 0, 0.0}
    };

    pthread_t hilos_busq[3];
    iniciar_pantalla_progreso("=== FASE 2: BUSCANDO CLAVE EN ARREGLO ORDENADO ===", 3);

    for (int i = 0; i < 3; i++) {
        pthread_create(&hilos_busq[i], NULL, hilo_busqueda, &tareas_busq[i]);
    }
    for (int i = 0; i < 3; i++) {
        pthread_join(hilos_busq[i], NULL);
    }

    finalizar_pantalla_progreso(3);

    printf("--- RESULTADOS DE BUSQUEDA (Clave buscada: %d) ---\n", clave);
    for (int i = 0; i < 3; i++) {
        printf("Metodo: %-14s | Apariciones: %3d | Tiempo: %.6f seg\n",
               tareas_busq[i].nombre,
               tareas_busq[i].apariciones,
               tareas_busq[i].tiempo);
    }

    // Liberar memoria
    free(base);
    for (int i = 0; i < 5; i++) {
        free(copias_ord[i]);
    }

    return 0;
}