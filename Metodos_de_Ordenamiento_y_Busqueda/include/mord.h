#ifndef MORD_H
#define MORD_H

// Gestión de pantalla compartida para hilos
void iniciar_pantalla_progreso(const char *titulo, int num_barras);
void finalizar_pantalla_progreso(int num_barras);
void actualizar_barra(const char *nombre, int fila, int actual, int n);

// Métodos de ordenamiento públicos
void Seleccion(int arr[], int n);
void Burbuja(int arr[], int n);
void Insercion(int arr[], int n);
void Quicksort(int arr[], int n);
void RadixSort(int arr[], int n);

#endif