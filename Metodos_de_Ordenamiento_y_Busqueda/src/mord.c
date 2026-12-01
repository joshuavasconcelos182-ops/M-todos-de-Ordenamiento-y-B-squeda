#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "mord.h"

#ifdef _WIN32
#include <windows.h>
#endif

static pthread_mutex_t mutex_pantalla = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    int ordenados;
    int total;
    int ultimo_pct;
} Progreso;

// ==========================================
// GESTIÓN DE BARRAS DE PROGRESO MULTIHILO
// ==========================================

void iniciar_pantalla_progreso(const char *titulo, int num_barras) {
#ifdef _WIN32
    // Fuerza salida UTF-8 para imprimir '▓' correctamente
    SetConsoleOutputCP(65001);

    // Habilita secuencias ANSI (\033[) en la consola de Windows
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif

    printf("\033[2J\033[H\033[?25l");
    printf("%s\n", titulo);
    for (int i = 0; i < num_barras + 1; i++) {
        printf("\n");
    }
    fflush(stdout);
}

void finalizar_pantalla_progreso(int num_barras) {
    printf("\033[%d;1H\033[?25h\n", num_barras + 3);
    fflush(stdout);
}

void actualizar_barra(const char *nombre, int fila, int actual, int n) {
    const int ancho_barra = 40;
    float porcentaje = (n > 0) ? (float)actual / n : 1.0f;
    if (porcentaje > 1.0f) porcentaje = 1.0f;
    int llenos = (int)(porcentaje * ancho_barra);

    pthread_mutex_lock(&mutex_pantalla);

    printf("\033[%d;1H%-15s [", fila, nombre);
    for (int i = 0; i < ancho_barra; i++) {
        if (i < llenos) {
            printf("▓");
        } else {
            printf(" ");
        }
    }
    printf("] %5.1f%%", porcentaje * 100.0f);
    fflush(stdout);

    pthread_mutex_unlock(&mutex_pantalla);
}
// ==========================================
// FUNCIONES AUXILIARES PRIVADAS (static)
// ==========================================

static int BuscarMenor(int arr[], int inicio, int n) {
    int pos_menor = inicio;
    for (int j = inicio + 1; j < n; j++) {
        if (arr[j] < arr[pos_menor]) {
            pos_menor = j;
        }
    }
    return pos_menor;
}

static void Intercambiar(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

static int Particion(int arr[], int bajo, int alto) {
    int pivote = arr[alto];
    int i = (bajo - 1);

    for (int j = bajo; j <= alto - 1; j++) {
        if (arr[j] <= pivote) {
            i++;
            Intercambiar(&arr[i], &arr[j]);
        }
    }
    Intercambiar(&arr[i + 1], &arr[alto]);
    return (i + 1);
}

static void quicksort_recursivo(int arr[], int izquierda, int derecha, Progreso *p) {
    if (izquierda < derecha) {
        int pi = Particion(arr, izquierda, derecha);

        p->ordenados++;
        int pct = (p->ordenados * 100) / p->total;
        if (pct != p->ultimo_pct) {
            p->ultimo_pct = pct;
            actualizar_barra("Quicksort", 5, p->ordenados, p->total);
        }

        quicksort_recursivo(arr, izquierda, pi - 1, p);
        quicksort_recursivo(arr, pi + 1, derecha, p);
    } else if (izquierda == derecha) {
        p->ordenados++;
        int pct = (p->ordenados * 100) / p->total;
        if (pct != p->ultimo_pct) {
            p->ultimo_pct = pct;
            actualizar_barra("Quicksort", 5, p->ordenados, p->total);
        }
    }
}

static int obtener_maximo(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

static void counting_sort_radix(int arr[], int n, int exp) {
    int *salida = malloc(n * sizeof(int));
    int conteo[10] = {0};

    if (!salida) return;

    for (int i = 0; i < n; i++) {
        conteo[(arr[i] / exp) % 10]++;
    }

    for (int i = 1; i < 10; i++) {
        conteo[i] += conteo[i - 1];
    }

    for (int i = n - 1; i >= 0; i--) {
        int digito = (arr[i] / exp) % 10;
        salida[conteo[digito] - 1] = arr[i];
        conteo[digito]--;
    }

    for (int i = 0; i < n; i++) {
        arr[i] = salida[i];
    }

    free(salida);
}

// ==========================================
// MÉTODOS DE ORDENAMIENTO PÚBLICOS
// ==========================================

void Seleccion(int arr[], int n) {
    int temp, pos_menor;
    int ultimo_pct = -1;

    for (int i = 0; i < n - 1; i++) {
        pos_menor = BuscarMenor(arr, i, n);
        temp = arr[i];
        arr[i] = arr[pos_menor];
        arr[pos_menor] = temp;

        int actual = (i + 1 == n - 1) ? n : i + 1;
        int pct = (actual * 100) / n;
        if (pct != ultimo_pct) {
            ultimo_pct = pct;
            actualizar_barra("Seleccion", 2, actual, n);
        }
    }
}

void Burbuja(int arr[], int n) {
    int aux;
    int ultimo_pct = -1;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                aux = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = aux;
            }
        }

        int pct = ((i + 1) * 100) / n;
        if (pct != ultimo_pct) {
            ultimo_pct = pct;
            actualizar_barra("Burbuja", 3, i + 1, n);
        }
    }
}

void Insercion(int arr[], int n) {
    int ultimo_pct = -1;

    for (int i = 1; i < n; i++) {
        int clave = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > clave) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = clave;

        int pct = ((i + 1) * 100) / n;
        if (pct != ultimo_pct) {
            ultimo_pct = pct;
            actualizar_barra("Insercion", 4, i + 1, n);
        }
    }
}

void Quicksort(int arr[], int n) {
    Progreso p = {0, n, -1};
    quicksort_recursivo(arr, 0, n - 1, &p);
    actualizar_barra("Quicksort", 5, n, n);
}

void RadixSort(int arr[], int n) {
    if (n <= 0) return;

    int max = obtener_maximo(arr, n);
    int total_digitos = 0;
    for (int temp = max; temp > 0; temp /= 10) {
        total_digitos++;
    }
    if (total_digitos == 0) total_digitos = 1;

    int pasada = 0;
    for (int exp = 1; max / exp > 0; exp *= 10) {
        counting_sort_radix(arr, n, exp);
        pasada++;
        actualizar_barra("RadixSort", 6, pasada, total_digitos);
    }
}