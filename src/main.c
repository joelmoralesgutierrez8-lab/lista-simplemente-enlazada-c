#include "linked_list.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    // 1. Declaracion e inicializacion de 4 nodos estaticos (en el Stack)
    node_t node_1 = { 45, 5.0, NULL };
    node_t node_2 = { 85, 10.5, NULL };
    node_t node_3 = { 56, 20.4, NULL };
    node_t node_4 = { 76, 36.8, NULL };

    // Puntero que indicara el inicio (cabeza) de la lista
    node_t *first_ptr = NULL;

    // 2. Enlace manual de los nodos estaticos
    node_1.next = &node_2;
    node_2.next = &node_3;
    node_3.next = &node_4;
    first_ptr = &node_1;

    // 3. Creacion y enlace de un 5to nodo dinamico (en el Heap) usando malloc
    node_4.next = malloc(sizeof(node_t));
    if (node_4.next == NULL) {
        fprintf(stderr, "Error: No se pudo asignar memoria para el 5to nodo.\n");
        return EXIT_FAILURE;
    }

    node_4.next->a = 102;
    node_4.next->b = 78.4;
    node_4.next->next = NULL;

    // 4. Recorrido e impresion de toda la lista enlazada
    printf("=== Recorrido de la Lista Simplemente Enlazada (Hibrida: Stack + Heap) ===\n");
    for (node_t *ptr = first_ptr; ptr != NULL; ptr = ptr->next) {
        printf("node: %p\tnode.a = %d\tnode.b = %.2f\tnext = %p\n",
               (void *)ptr, ptr->a, ptr->b, (void *)ptr->next);
    }

    // 5. Liberacion de la memoria dinamica asignada al 5to nodo
    free(node_4.next);
    node_4.next = NULL;

    return EXIT_SUCCESS;
}
