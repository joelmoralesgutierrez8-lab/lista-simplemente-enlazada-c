#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdbool.h>
#include <stddef.h>

/**
 * Nodo de una lista simplemente enlazada con datos heterogeneos
 * y apuntador autorreferenciado al siguiente nodo.
 */
typedef struct node {
    int a;
    double b;
    struct node *next;
} node_t;

/**
 * Reserva e inicializa un nuevo nodo en el Heap.
 * Retorna NULL si falla la asignacion de memoria.
 */
node_t *crear_nodo(int a, double b);

/**
 * Inserta un nuevo nodo al inicio de la lista (O(1) - Push).
 * Retorna true si tuvo exito, false si head es NULL o falla malloc.
 */
bool insertar_inicio(node_t **head, int a, double b);

/**
 * Inserta un nuevo nodo al final de la lista (O(n) - Append).
 * Retorna true si tuvo exito, false si head es NULL o falla malloc.
 */
bool insertar_final(node_t **head, int a, double b);

/**
 * Busca secuencialmente el primer nodo cuyo campo 'a' sea igual a x (O(n)).
 * Retorna la direccion del nodo encontrado o NULL si no existe.
 */
node_t *buscar_lista(node_t *head, int x);

/**
 * Elimina el primer nodo de la lista (O(1) - Pop).
 * Si a_out o b_out no son NULL, almacena en ellos los valores extraidos.
 * Retorna true si se elimino un nodo, false si head es NULL o la lista esta vacia.
 */
bool eliminar_inicio(node_t **head, int *a_out, double *b_out);

/**
 * Elimina la primera ocurrencia de un nodo cuyo campo 'a' sea igual a x (O(n)).
 * Retorna true si se encontro y elimino el nodo, false en caso contrario.
 */
bool eliminar_por_valor(node_t **head, int x);

/**
 * Calcula la cantidad de nodos presentes en la lista (O(n)).
 */
size_t longitud_lista(const node_t *head);

/**
 * Invierte el orden de los nodos de la lista en su lugar (O(n) tiempo, O(1) espacio).
 */
void invertir_lista(node_t **head);

/**
 * Imprime la lista completa con formato visual en stdout.
 */
void imprimir_lista(const char *titulo, const node_t *head);

/**
 * Libera toda la memoria dinamica de la lista y asigna *head = NULL (O(n)).
 */
void liberar_lista(node_t **head);

#endif /* LINKED_LIST_H */
