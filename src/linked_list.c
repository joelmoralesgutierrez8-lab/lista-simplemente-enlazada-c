#include "linked_list.h"

#include <stdio.h>
#include <stdlib.h>

node_t *crear_nodo(int a, double b) {
    node_t *nuevo = malloc(sizeof(*nuevo));
    if (nuevo == NULL) {
        return NULL;
    }
    nuevo->a = a;
    nuevo->b = b;
    nuevo->next = NULL;
    return nuevo;
}

bool insertar_inicio(node_t **head, int a, double b) {
    if (head == NULL) {
        return false;
    }
    node_t *nuevo = crear_nodo(a, b);
    if (nuevo == NULL) {
        return false;
    }
    nuevo->next = *head;
    *head = nuevo;
    return true;
}

bool insertar_final(node_t **head, int a, double b) {
    if (head == NULL) {
        return false;
    }
    node_t *nuevo = crear_nodo(a, b);
    if (nuevo == NULL) {
        return false;
    }
    if (*head == NULL) {
        *head = nuevo;
        return true;
    }
    node_t *ptr = *head;
    while (ptr->next != NULL) {
        ptr = ptr->next;
    }
    ptr->next = nuevo;
    return true;
}

node_t *buscar_lista(node_t *head, int x) {
    for (node_t *ptr = head; ptr != NULL; ptr = ptr->next) {
        if (ptr->a == x) {
            return ptr;
        }
    }
    return NULL;
}

bool eliminar_inicio(node_t **head, int *a_out, double *b_out) {
    if (head == NULL || *head == NULL) {
        return false;
    }
    node_t *temp = *head;
    if (a_out != NULL) {
        *a_out = temp->a;
    }
    if (b_out != NULL) {
        *b_out = temp->b;
    }
    *head = temp->next;
    free(temp);
    return true;
}

bool eliminar_por_valor(node_t **head, int x) {
    if (head == NULL || *head == NULL) {
        return false;
    }
    node_t *actual = *head;
    node_t *anterior = NULL;

    while (actual != NULL) {
        if (actual->a == x) {
            if (anterior == NULL) {
                *head = actual->next;
            } else {
                anterior->next = actual->next;
            }
            free(actual);
            return true;
        }
        anterior = actual;
        actual = actual->next;
    }
    return false;
}

size_t longitud_lista(const node_t *head) {
    size_t count = 0;
    for (const node_t *ptr = head; ptr != NULL; ptr = ptr->next) {
        count++;
    }
    return count;
}

void invertir_lista(node_t **head) {
    if (head == NULL || *head == NULL) {
        return;
    }
    node_t *anterior = NULL;
    node_t *actual = *head;
    while (actual != NULL) {
        node_t *siguiente = actual->next;
        actual->next = anterior;
        anterior = actual;
        actual = siguiente;
    }
    *head = anterior;
}

void imprimir_lista(const char *titulo, const node_t *head) {
    if (titulo != NULL) {
        printf("\n--- %s ---\n", titulo);
    }
    printf("first_ptr -> ");
    for (const node_t *ptr = head; ptr != NULL; ptr = ptr->next) {
        printf("[a=%d | b=%.2f] -> ", ptr->a, ptr->b);
    }
    printf("NULL\n");
}

void liberar_lista(node_t **head) {
    if (head == NULL) {
        return;
    }
    node_t *actual = *head;
    while (actual != NULL) {
        node_t *siguiente = actual->next;
        free(actual);
        actual = siguiente;
    }
    *head = NULL;
}
