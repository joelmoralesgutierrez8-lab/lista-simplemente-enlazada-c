# Lista Simplemente Enlazada en C (`Singly Linked List`)

[![C CI (GCC, ASan, Valgrind)](https://github.com/joelmoralesgutierrez8-lab/lista-simplemente-enlazada-c/actions/workflows/ci.yml/badge.svg)](https://github.com/joelmoralesgutierrez8-lab/lista-simplemente-enlazada-c/actions/workflows/ci.yml)
![C Standard](https://img.shields.io/badge/C-ISO%20C11-blue.svg)
![Sanitizers](https://img.shields.io/badge/Sanitizers-ASan%20%2B%20UBSan%20%2B%20Valgrind-brightgreen.svg)

**Autor:** Joel Morales Gutiérrez  
**Materia:** Algoritmos y Estructuras de Datos  
**Institución:** Unidad Profesional Interdisciplinaria de Ingeniería "Alejo Peralta" Puebla (UPIIAP - IPN)

---

## Descripción del Proyecto

Implementación modular en **ISO C11** de una **Lista Simplemente Enlazada (Singly Linked List)** acompañada de pruebas unitarias, verificación automatizada de memoria (**AddressSanitizer**, **UBSan** y **Valgrind** en GitHub Actions), un **benchmark cuantitativo en C + Python** sobre localidad de caché y documentación técnica (reporte en LaTeX e infografía interactiva en HTML).

### Conceptos Cubiertos
1. **Arquitectura Modular en C11:** Separación limpia entre interfaz (`include/linked_list.h`) e implementación (`src/linked_list.c`), sin *casts* innecesarios a `malloc()` y con códigos de retorno explícitos (`bool` / `NULL`).
2. **Estructura Autorreferenciada (`struct node`):** Encapsulamiento de datos heterogéneos (`int a`, `double b`) y apuntador al sucesor (`struct node *next`), con alineación de 24 bytes en 64 bits.
3. **Enlace Híbrido (Stack + Heap):** Construcción de 4 nodos automáticos en el *Stack* enlazados con un 5.º nodo dinámico en el *Heap* en `src/main.c`.
4. **Operaciones Completas y Extensión a Pilas (LIFO):** Inserción al inicio (`Push`) y final (`Append`), búsqueda secuencial (`buscar_lista`), eliminación al inicio (`Pop`) y por valor (`eliminar_por_valor`), cálculo de longitud (`longitud_lista`), inversión en sitio (`invertir_lista`) y liberación sin fugas (`liberar_lista`).
5. **Análisis Empírico de Localidad de Caché:** Benchmark con `clock_gettime` comparando `linked_list` frente a un arreglo dinámico contiguo (`malloc`/`realloc`) de $N = 10^3$ a $10^6$.

---

## Estructura del Repositorio

```text
lista-simplemente-enlazada-c/
├── include/
│   └── linked_list.h               # Interfaz publica de node_t y operaciones (include guards)
├── src/
│   ├── linked_list.c               # Implementacion ISO C11 de todas las operaciones
│   ├── main.c                      # Ejemplo didactico hibrido (4 nodos Stack + 5to nodo Heap)
│   └── ejemplos_operaciones.c      # Demostracion de insercion, busqueda, Pop, inversion y borrado
├── tests/
│   └── test_list.c                 # Pruebas unitarias con <assert.h> (casos borde y memoria)
├── benchmarks/
│   ├── bench_list_vs_array.c       # Benchmark en C con clock_gettime (N = 10^3..10^6)
│   ├── plot_benchmark.py           # Graficacion log-log con pandas y matplotlib
│   ├── resultados.csv              # Datos empiricos exportados
│   └── benchmark_cache_locality.png # Grafica comparativa generada
├── reporte/
│   └── reporte_lista_enlazada.tex  # Reporte tecnico en LaTeX con diagramas TikZ
├── .github/workflows/
│   └── ci.yml                      # CI en Ubuntu: GCC (-Werror), ASan/UBSan y Valgrind
├── Makefile                        # Automatizacion de compilacion, ejecucion, tests y ASan
├── notas_clase.html                # Infografia tecnica con diagramas SVG (Stack/Heap, traza, Pila)
└── README.md                       # Documentacion general
```

---

## Compilación, Ejecución y Pruebas (`Makefile`)

Requisitos: `gcc`, `make` (y opcionalmente `python3` con `pandas` y `matplotlib` para regenerar la gráfica).

```bash
make all           # Compila main_lista, ejemplos_lista y test_list (-Wall -Wextra -Werror -pedantic -std=c11)
make run-main      # Ejecuta el ejemplo hibrido Stack + Heap
make run-ejemplos  # Ejecuta la demostracion completa de operaciones
make test          # Ejecuta la suite de pruebas unitarias
make asan          # Compila y ejecuta tests con AddressSanitizer y UndefinedBehaviorSanitizer
make bench         # Ejecuta el benchmark C y genera benchmarks/resultados.csv
make clean         # Elimina el directorio build/
```

Para regenerar la gráfica del benchmark:
```bash
python3 benchmarks/plot_benchmark.py
```

---

## Complejidad Asintótica

| Operación | Función | Tiempo | Espacio Auxiliar | Notas |
| :--- | :--- | :---: | :---: | :--- |
| Inserción al inicio (`Push`) | `insertar_inicio` | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ | Reasigna únicamente el puntero `head`. |
| Inserción al final (`Append`) | `insertar_final` | $\mathcal{O}(n)$ | $\mathcal{O}(1)$ | Recorre hasta el último nodo (`next == NULL`). |
| Búsqueda secuencial | `buscar_lista` | $\mathcal{O}(n)$ | $\mathcal{O}(1)$ | Sin acceso aleatorio; depende de *pointer chasing*. |
| Eliminación al inicio (`Pop`) | `eliminar_inicio` | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ | Ideal para disciplina LIFO (Pila). |
| Eliminación por valor | `eliminar_por_valor` | $\mathcal{O}(n)$ | $\mathcal{O}(1)$ | Elimina primera ocurrencia (inicio, medio o final). |
| Longitud | `longitud_lista` | $\mathcal{O}(n)$ | $\mathcal{O}(1)$ | Cuenta nodos secuencialmente. |
| Inversión en sitio | `invertir_lista` | $\mathcal{O}(n)$ | $\mathcal{O}(1)$ | Invierte enlaces usando 3 apuntadores. |
| Liberación total | `liberar_lista` | $\mathcal{O}(n)$ | $\mathcal{O}(1)$ | Libera cada nodo y asigna `*head = NULL`. |

---

## Benchmark Cuantitativo: Localidad de Caché (*Cache Locality*)

![Benchmark Lista Enlazada vs Arreglo Dinámico](benchmarks/benchmark_cache_locality.png)

Resultados medidos con `clock_gettime(CLOCK_MONOTONIC)` compilado con `gcc -O2 -std=c11`:

| $N$ | Inserción inicio — Lista ($\mu\text{s}$) | Inserción inicio — Arreglo ($\mu\text{s}$) | Recorrido — Lista ($\text{ms}$) | Recorrido — Arreglo ($\text{ms}$) |
| ---: | ---: | ---: | ---: | ---: |
| $10^3$ | `0.05` | `0.52` | `0.004` | `0.003` |
| $10^4$ | `0.03` | `5.03` | `0.039` | `0.026` |
| $10^5$ | `0.03` | `40.86` | `0.315` | `0.158` |
| $10^6$ | `0.09` | `1,312.84` | `4.630` | `1.809` |

### ¿Por qué el recorrido $\mathcal{O}(n)$ de la lista es más lento?
- **Inserción al inicio ($\mathcal{O}(1)$ vs. $\mathcal{O}(n)$):** Para $N = 10^6$, la lista enlazada inserta en **~0.09 µs** (~14,000× más rápido), mientras que el arreglo dinámico debe desplazar $N$ elementos con `memmove()`.
- **Recorrido secuencial ($\mathcal{O}(n)$ en ambos):** Aunque comparten la misma complejidad asintótica, el arreglo dinámico resulta **~2.6× más rápido** en $N = 10^6$. En un arreglo contiguo, cada línea de caché de 64 bytes trae múltiples elementos adyacentes y el *hardware prefetcher* predice las siguientes lecturas. En la lista enlazada, cada nodo ocupa más memoria (24 bytes + metadatos del asignador) y el procesador debe resolver una cadena de dependencias de punteros (*pointer chasing*, `ptr = ptr->next`), provocando más **cache misses** en L1/L2/L3 conforme $N$ crece.

---

## Compilación del Reporte en LaTeX

```bash
cd reporte
pdflatex reporte_lista_enlazada.tex
pdflatex reporte_lista_enlazada.tex
```
