# Carrera de Algoritmos en C

**Métodos de ordenamiento y búsqueda concurrentes**

Este proyecto es una aplicación de consola escrita en C que genera datos aleatorios, ejecuta varios algoritmos de forma simultánea y compara su rendimiento en tiempo real.

## ¿Qué hace el programa?

El proceso se desarrolla en dos etapas:

1. **Ordenamiento**  
   Crea 30,000 enteros aleatorios entre `0` y `5000` y genera una copia independiente para cada método.

2. **Búsqueda**  
   Solicita al usuario una clave entre `0` y `5000`, utiliza el arreglo que obtuvo con Quicksort y cuenta todas las apariciones de esa clave.

Los resultados muestran los segundos empleados por cada hilo y permiten observar qué método responde más rápido en la ejecución.

---

## Métodos disponibles

### Ordenamiento

| Método | Implementación | Complejidad promedio |
|---|---|---|
| Selección | `Seleccion` | O(n²) |
| Burbuja | `Burbuja` | O(n²) |
| Inserción | `Insercion` | O(n²) |
| Quicksort | `Quicksort` | O(n log n) |
| Radix Sort | `RadixSort` | O(d × (n + k)) |

Los cinco métodos se ejecutan al mismo tiempo mediante `pthread_create`. Cada método trabaja sobre su propia copia del arreglo, por lo que no modifica el conjunto utilizado por los demás.

### Búsqueda

| Método | Implementación | Complejidad |
|---|---|---|
| Secuencial | `BusquedaSecuencial` | O(n) |
| Binaria | `BusquedaBinaria` | O(log n) |
| Interpolación | `BusquedaInterpolacion` | O(log log n) en datos uniformemente distribuidos |

Las búsquedas también se ejecutan mediante hilos. Los tres métodos cuentan todas las apariciones consecutivas de la clave dentro del arreglo ordenado.

---

## Interfaz en consola

La pantalla utiliza barras ASCII/ANSI y barridos por fila para mostrar el avance de cada hilo.

```text
=== FASE 1: ORDENANDO ARREGLO CONCURRENTEMENTE ===

Seleccion       [▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓] 100.0%
Burbuja         [▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓] 100.0%
Insercion       [▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓] 100.0%
Quicksort       [▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓] 100.0%
RadixSort       [▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓] 100.0%
```

En Windows, el programa configura UTF-8 y el modo de terminal virtual. En sistemas POSIX utiliza las secuencias ANSI compatibles con la terminal.

---

## Estructura del proyecto

```text
Metodos-de-Ordenamiento-y-Busqueda/
├── include/
│   ├── mord.h       # Interfaz de ordenamiento y progreso
│   ├── search.h     # Interfaz de los métodos de búsqueda
│   └── simdata.h    # Interfaz para crear datos aleatorios
├── src/
│   ├── mord.c       # Algoritmos de ordenamiento y barras
│   ├── search.c     # Algoritmos de búsqueda
│   ├── searchMain.c # Hilos, medición y flujo principal
│   └── simdata.c    # Generación del arreglo aleatorio
├── build/
│   └── searchMain.exe
├── .gitignore
└── README.md
```

---

## Requisitos

- Compilador GCC compatible con C.
- Implementación de POSIX Threads (`pthread`) incluida en el entorno de compilación.
- En Windows: MinGW/MSYS2 o un entorno que proporcione `gcc` y `pthread`.

---

## Compilación

Desde la raíz del proyecto:

```powershell
gcc -Iinclude src/searchMain.c src/mord.c src/search.c src/simdata.c -o build/searchMain.exe -pthread
```

Para Linux o macOS, puede generar un ejecutable sin extensión:

```bash
mkdir -p build
gcc -Iinclude src/searchMain.c src/mord.c src/search.c src/simdata.c -o build/searchMain -pthread
```

---

## Ejecución

### Windows

```powershell
.\build\searchMain.exe
```

### Linux / macOS

```bash
./build/searchMain
```

Al comenzar, el programa ordena y compara los cinco métodos. Después solicita:

```text
Ingresa el numero clave a buscar (entre 0 y 5000):
```

Introduzca un entero y espere el resultado de las búsquedas.

---

## Ejemplo de salida

```text
--- RESULTADOS DE ORDENAMIENTO (30000 elementos) ---
Seleccion    : 1.234567 segundos
Burbuja      : 1.345678 segundos
Insercion    : 0.567890 segundos
Quicksort    : 0.004321 segundos
RadixSort    : 0.006789 segundos

--- RESULTADOS DE BUSQUEDA (Clave buscada: 250) ---
Metodo: Secuencial     | Apariciones:  6 | Tiempo: 0.000123 seg
Metodo: Binaria        | Apariciones:  6 | Tiempo: 0.000004 seg
Metodo: Interpolacion  | Apariciones:  6 | Tiempo: 0.000003 seg
```

Los tiempos y cantidades son variables porque los datos se generan aleatoriamente en cada ejecución.

---

## Detalles técnicos

- Los arreglos se reservan dinámicamente con `malloc`.
- Las copias independientes evitan carreras entre los algoritmos de ordenamiento.
- Un mutex protege las impresiones de las barras compartidas.
- Windows utiliza `QueryPerformanceCounter`; los sistemas POSIX usan `clock_gettime` con reloj monótono.
- Las funciones de búsqueda devuelven el número de coincidencias y no la posición de la primera clave.
