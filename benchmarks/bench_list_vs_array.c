#define _POSIX_C_SOURCE 200809L

#include "linked_list.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int a;
    double b;
} item_t;

typedef struct {
    item_t *data;
    size_t size;
    size_t capacity;
} dyn_array_t;

static double elapsed_ns(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) * 1e9 +
           (double)(end.tv_nsec - start.tv_nsec);
}

static bool array_init(dyn_array_t *arr, size_t initial_cap) {
    arr->data = malloc(initial_cap * sizeof(item_t));
    if (arr->data == NULL) {
        return false;
    }
    arr->size = 0;
    arr->capacity = initial_cap;
    return true;
}

static bool array_grow(dyn_array_t *arr) {
    size_t new_cap = (arr->capacity == 0) ? 16 : arr->capacity * 2;
    item_t *tmp = realloc(arr->data, new_cap * sizeof(item_t));
    if (tmp == NULL) {
        return false;
    }
    arr->data = tmp;
    arr->capacity = new_cap;
    return true;
}

static bool array_push_back(dyn_array_t *arr, int a, double b) {
    if (arr->size == arr->capacity && !array_grow(arr)) {
        return false;
    }
    arr->data[arr->size].a = a;
    arr->data[arr->size].b = b;
    arr->size++;
    return true;
}

static bool array_insert_head(dyn_array_t *arr, int a, double b) {
    if (arr->size == arr->capacity && !array_grow(arr)) {
        return false;
    }
    if (arr->size > 0) {
        memmove(&arr->data[1], &arr->data[0], arr->size * sizeof(item_t));
    }
    arr->data[0].a = a;
    arr->data[0].b = b;
    arr->size++;
    return true;
}

static void array_free(dyn_array_t *arr) {
    free(arr->data);
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;
}

/* Evita que el compilador elimine el ciclo de recorrido con -O2 */
static volatile double g_sink = 0.0;

int main(void) {
    const size_t sizes[] = {1000, 10000, 100000, 1000000};
    const size_t num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    FILE *csv = fopen("benchmarks/resultados.csv", "w");
    if (csv == NULL) {
        perror("Error al abrir benchmarks/resultados.csv");
        return EXIT_FAILURE;
    }

    fprintf(csv, "n,estructura,operacion,tiempo_ms,tiempo_us\n");
    printf("%-10s %-14s %-22s %12s %12s\n",
           "N", "Estructura", "Operacion", "Tiempo (ms)", "Tiempo (us)");
    printf("--------------------------------------------------------------------------\n");

    for (size_t s = 0; s < num_sizes; s++) {
        size_t n = sizes[s];
        size_t head_reps = (n >= 1000000) ? 20 : (n >= 100000 ? 100 : 500);
        size_t trav_reps = (n >= 1000000) ? 5 : (n >= 100000 ? 20 : (n >= 10000 ? 100 : 500));

        /* 1. Construccion inicial de ambas estructuras con N elementos */
        node_t *list = NULL;
        for (size_t i = 0; i < n; i++) {
            if (!insertar_inicio(&list, (int)i, (double)i * 0.5)) {
                fprintf(stderr, "Error de memoria construyendo linked_list\n");
                liberar_lista(&list);
                fclose(csv);
                return EXIT_FAILURE;
            }
        }

        dyn_array_t arr;
        if (!array_init(&arr, 16)) {
            fprintf(stderr, "Error de memoria inicializando dynamic_array\n");
            liberar_lista(&list);
            fclose(csv);
            return EXIT_FAILURE;
        }
        for (size_t i = 0; i < n; i++) {
            if (!array_push_back(&arr, (int)i, (double)i * 0.5)) {
                fprintf(stderr, "Error de memoria construyendo dynamic_array\n");
                array_free(&arr);
                liberar_lista(&list);
                fclose(csv);
                return EXIT_FAILURE;
            }
        }

        struct timespec t0, t1;

        /* 2. Benchmark: Recorrido secuencial completo O(n) */
        clock_gettime(CLOCK_MONOTONIC, &t0);
        double acc_list = 0.0;
        for (size_t r = 0; r < trav_reps; r++) {
            for (const node_t *ptr = list; ptr != NULL; ptr = ptr->next) {
                acc_list += (double)ptr->a + ptr->b;
            }
        }
        clock_gettime(CLOCK_MONOTONIC, &t1);
        g_sink = acc_list;
        double list_trav_us = (elapsed_ns(t0, t1) / (double)trav_reps) / 1e3;
        double list_trav_ms = list_trav_us / 1e3;

        clock_gettime(CLOCK_MONOTONIC, &t0);
        double acc_arr = 0.0;
        for (size_t r = 0; r < trav_reps; r++) {
            for (size_t i = 0; i < arr.size; i++) {
                acc_arr += (double)arr.data[i].a + arr.data[i].b;
            }
        }
        clock_gettime(CLOCK_MONOTONIC, &t1);
        g_sink = acc_arr;
        double arr_trav_us = (elapsed_ns(t0, t1) / (double)trav_reps) / 1e3;
        double arr_trav_ms = arr_trav_us / 1e3;

        /* 3. Benchmark: Insercion al inicio (latencia promedio por insercion) */
        clock_gettime(CLOCK_MONOTONIC, &t0);
        for (size_t r = 0; r < head_reps; r++) {
            if (!insertar_inicio(&list, (int)r, (double)r * 0.25)) {
                fprintf(stderr, "Error de memoria en insertar_inicio\n");
                array_free(&arr);
                liberar_lista(&list);
                fclose(csv);
                return EXIT_FAILURE;
            }
        }
        clock_gettime(CLOCK_MONOTONIC, &t1);
        double list_ins_us = (elapsed_ns(t0, t1) / (double)head_reps) / 1e3;
        double list_ins_ms = list_ins_us / 1e3;

        clock_gettime(CLOCK_MONOTONIC, &t0);
        for (size_t r = 0; r < head_reps; r++) {
            if (!array_insert_head(&arr, (int)r, (double)r * 0.25)) {
                fprintf(stderr, "Error de memoria en array_insert_head\n");
                array_free(&arr);
                liberar_lista(&list);
                fclose(csv);
                return EXIT_FAILURE;
            }
        }
        clock_gettime(CLOCK_MONOTONIC, &t1);
        double arr_ins_us = (elapsed_ns(t0, t1) / (double)head_reps) / 1e3;
        double arr_ins_ms = arr_ins_us / 1e3;

        /* Registro en CSV y consola */
        fprintf(csv, "%zu,linked_list,insercion_inicio,%.6f,%.4f\n", n, list_ins_ms, list_ins_us);
        fprintf(csv, "%zu,dynamic_array,insercion_inicio,%.6f,%.4f\n", n, arr_ins_ms, arr_ins_us);
        fprintf(csv, "%zu,linked_list,recorrido_secuencial,%.6f,%.4f\n", n, list_trav_ms, list_trav_us);
        fprintf(csv, "%zu,dynamic_array,recorrido_secuencial,%.6f,%.4f\n", n, arr_trav_ms, arr_trav_us);

        printf("%-10zu %-14s %-22s %12.6f %12.4f\n", n, "linked_list", "insercion_inicio", list_ins_ms, list_ins_us);
        printf("%-10zu %-14s %-22s %12.6f %12.4f\n", n, "dynamic_array", "insercion_inicio", arr_ins_ms, arr_ins_us);
        printf("%-10zu %-14s %-22s %12.6f %12.4f\n", n, "linked_list", "recorrido_secuencial", list_trav_ms, list_trav_us);
        printf("%-10zu %-14s %-22s %12.6f %12.4f\n", n, "dynamic_array", "recorrido_secuencial", arr_trav_ms, arr_trav_us);

        array_free(&arr);
        liberar_lista(&list);
    }

    fclose(csv);
    printf("\nResultados exportados a benchmarks/resultados.csv\n");
    return EXIT_SUCCESS;
}
