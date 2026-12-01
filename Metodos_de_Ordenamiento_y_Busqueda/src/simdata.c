#include <stdlib.h>
#include <time.h>
#include "simdata.h"

int* generar_arreglo_aleatorio(int n, int max_val) {
    int *arr = malloc(n * sizeof(int));
    if (!arr) return NULL;

    static int semilla_iniciada = 0;
    if (!semilla_iniciada) {
        srand((unsigned int)time(NULL));
        semilla_iniciada = 1;
    }

    for (int i = 0; i < n; i++) {
        arr[i] = rand() % (max_val + 1);
    }
    return arr;
}