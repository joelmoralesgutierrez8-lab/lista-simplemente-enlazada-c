/*
 * ============================================================================
 * Archivo:     ejemplos_operaciones.c
 * Tema:        Lista Simplemente Enlazada (Singly Linked List)
 * Autor:       Joel Morales Gutierrez
 * Materia:     Algoritmos y Estructuras de Datos
 * Institucion: Unidad Profesional Interdisciplinaria de Ingenieria
 *              "Alejo Peralta" Puebla (UPIIP - IPN)
 * Descripcion: Demostracion practica de operaciones fundamentales:
 *              1. Insercion al inicio O(1) (Push en Pila)
 *              2. Insercion al final O(n) (Append)
 *              3. Busqueda secuencial O(n) (buscar_lista)
 *              4. Eliminacion al inicio O(1) (Pop) y por valor O(n)
 *              5. Longitud O(n), inversion en sitio O(n) y liberacion total
 * ============================================================================
 */

#include "linked_list.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    node_t *first_ptr = NULL;

    /* 1. Construccion de la lista de la traza vista en clase */
    if (!insertar_final(&first_ptr, 16, 5.5) ||
        !insertar_final(&first_ptr, 21, 3.5) ||
        !insertar_final(&first_ptr, 30, 7.5)) {
        fprintf(stderr, "Error: Fallo de asignacion de memoria.\n");
        liberar_lista(&first_ptr);
        return EXIT_FAILURE;
    }
    imprimir_lista("Ejemplo A: Lista inicial (traza de clase)", first_ptr);
    printf("Longitud actual: %zu nodos\n", longitud_lista(first_ptr));

    /* 2. Prueba de buscar_lista con un valor existente (21) y uno inexistente (5) */
    int objetivos[] = {21, 5};
    for (size_t i = 0; i < sizeof(objetivos) / sizeof(objetivos[0]); i++) {
        int x = objetivos[i];
        node_t *encontrado = buscar_lista(first_ptr, x);
        if (encontrado != NULL) {
            printf("[buscar_lista x=%d] ENCONTRADO en %p -> (a=%d, b=%.2f)\n",
                   x, (void *)encontrado, encontrado->a, encontrado->b);
        } else {
            printf("[buscar_lista x=%d] NO ENCONTRADO (retorno NULL)\n", x);
        }
    }

    /* 3. Insercion al inicio O(1) (Comportamiento de Pila / Stack: Push) */
    if (!insertar_inicio(&first_ptr, 99, 1.25)) {
        fprintf(stderr, "Error: Fallo de asignacion de memoria en insertar_inicio.\n");
        liberar_lista(&first_ptr);
        return EXIT_FAILURE;
    }
    imprimir_lista("Ejemplo B: Tras insertar_inicio (Push a=99, b=1.25) en O(1)", first_ptr);

    /* 4. Extraccion al inicio O(1) (Comportamiento de Pila / Stack: Pop) */
    int a_extraido = 0;
    double b_extraido = 0.0;
    if (eliminar_inicio(&first_ptr, &a_extraido, &b_extraido)) {
        printf("\n[Pop / eliminar_inicio] Nodo extraido: a=%d, b=%.2f\n",
               a_extraido, b_extraido);
    }
    imprimir_lista("Ejemplo C: Lista tras eliminar_inicio (Pop) en O(1)", first_ptr);

    /* 5. Inversion en sitio O(n) */
    invertir_lista(&first_ptr);
    imprimir_lista("Ejemplo D: Lista tras invertir_lista() en O(n)", first_ptr);

    /* 6. Eliminacion por valor O(n) */
    if (eliminar_por_valor(&first_ptr, 21)) {
        printf("\n[eliminar_por_valor x=21] Nodo eliminado correctamente.\n");
    }
    imprimir_lista("Ejemplo E: Lista tras eliminar_por_valor(21)", first_ptr);

    /* 7. Liberacion total de la memoria reservada */
    liberar_lista(&first_ptr);
    imprimir_lista("Ejemplo F: Lista tras liberar_lista()", first_ptr);

    return EXIT_SUCCESS;
}
