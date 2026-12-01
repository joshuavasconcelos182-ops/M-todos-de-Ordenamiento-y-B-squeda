#ifndef SEARCH_H
#define SEARCH_H

// Métodos de búsqueda públicos (devuelven la cantidad de apariciones de 'clave')
int BusquedaSecuencial(int arr[], int n, int clave);
int BusquedaBinaria(int arr[], int n, int clave);
int BusquedaInterpolacion(int arr[], int n, int clave);

#endif