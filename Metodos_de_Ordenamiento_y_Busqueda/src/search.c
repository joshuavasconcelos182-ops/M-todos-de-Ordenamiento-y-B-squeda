#include "search.h"
#include "mord.h"

int BusquedaSecuencial(int arr[], int n, int clave) {
    int conteo = 0;
    int ultimo_pct = -1;

    for (int i = 0; i < n; i++) {
        if (arr[i] == clave) {
            conteo++;
        }

        int pct = ((i + 1) * 100) / n;
        if (pct != ultimo_pct) {
            ultimo_pct = pct;
            actualizar_barra("Secuencial", 2, i + 1, n);
        }
    }
    return conteo;
}

int BusquedaBinaria(int arr[], int n, int clave) {
    int bajo = 0, alto = n - 1;
    int encontrado = -1;
    int rango_inicial = n;

    while (bajo <= alto) {
        int medio = bajo + (alto - bajo) / 2;
        int descartados = rango_inicial - (alto - bajo + 1);
        actualizar_barra("Binaria", 3, descartados, rango_inicial);

        if (arr[medio] == clave) {
            encontrado = medio;
            break;
        } else if (arr[medio] < clave) {
            bajo = medio + 1;
        } else {
            alto = medio - 1;
        }
    }

    int conteo = 0;
    if (encontrado != -1) {
        conteo = 1;
        // Contar repetidos a la izquierda
        int izq = encontrado - 1;
        while (izq >= 0 && arr[izq] == clave) {
            conteo++;
            izq--;
        }
        // Contar repetidos a la derecha
        int der = encontrado + 1;
        while (der < n && arr[der] == clave) {
            conteo++;
            der++;
        }
    }

    actualizar_barra("Binaria", 3, n, n);
    return conteo;
}

int BusquedaInterpolacion(int arr[], int n, int clave) {
    int bajo = 0, alto = n - 1;
    int encontrado = -1;
    int rango_inicial = n;

    while (bajo <= alto && clave >= arr[bajo] && clave <= arr[alto]) {
        int descartados = rango_inicial - (alto - bajo + 1);
        actualizar_barra("Interpolacion", 4, descartados, rango_inicial);

        if (bajo == alto) {
            if (arr[bajo] == clave) encontrado = bajo;
            break;
        }

        // Fórmula de interpolación (usando long long para evitar desbordamiento)
        int pos = bajo + (int)(((double)(alto - bajo) / (arr[alto] - arr[bajo])) * (clave - arr[bajo]));

        if (arr[pos] == clave) {
            encontrado = pos;
            break;
        } else if (arr[pos] < clave) {
            bajo = pos + 1;
        } else {
            alto = pos - 1;
        }
    }

    int conteo = 0;
    if (encontrado != -1) {
        conteo = 1;
        int izq = encontrado - 1;
        while (izq >= 0 && arr[izq] == clave) {
            conteo++;
            izq--;
        }
        int der = encontrado + 1;
        while (der < n && arr[der] == clave) {
            conteo++;
            der++;
        }
    }

    actualizar_barra("Interpolacion", 4, n, n);
    return conteo;
}