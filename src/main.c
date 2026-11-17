#include <stdio.h>
#include <stdlib.h>

// Definición de la estructura del nodo (deducida del diagrama y el código)
typedef struct node {
    int a;
    double b;
    struct node *next;
} node_t;

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    // 1. Declaración e inicialización de 4 nodos estáticos (en el stack)
    node_t node_1 = { 45, 5.0, NULL };
    node_t node_2 = { 85, 10.5, NULL };
    node_t node_3 = { 56, 20.4, NULL };
    node_t node_4 = { 76, 36.8, NULL };
    
    // Puntero que indicará el inicio (cabeza) de la lista
    node_t *first_ptr = NULL;

    // 2. Enlace manual de los nodos estáticos
    node_1.next = &node_2;
    node_2.next = &node_3;
    node_3.next = &node_4;
    first_ptr = &node_1; // first_ptr apunta al primer elemento

    // 3. Creación y enlace de un 5to nodo dinámico (en el heap) usando malloc
    node_4.next = (node_t*)malloc(sizeof(node_t));
    
    // Verificación opcional de seguridad por si falla malloc
    if (node_4.next != NULL) {
        node_4.next->a = 102;
        node_4.next->b = 78.4;
        node_4.next->next = NULL; // El último nodo siempre apunta a NULL
    }

    // 4. Recorrido e impresión de toda la lista ligada
    printf("=== Recorrido de la Lista Simplemente Enlazada (Hibrida: Stack + Heap) ===\n");
    for (node_t *ptr = first_ptr; ptr != NULL; ptr = ptr->next) {
        printf("node: %p\tnode.a = %d\tnode.b = %.2f\tnext = %p\n",
               (void*)ptr, ptr->a, ptr->b, (void*)ptr->next);
    }

    // 5. Liberación de la memoria dinámica asignada al 5to nodo
    free(node_4.next);
    node_4.next = NULL;

    return 0;
}
