/*
 * ============================================================================
 * Archivo:     ejemplos_operaciones.c
 * Tema:        Lista Simplemente Ligada / Enlazada (Singly Linked List)
 * Autor:       Joel Morales Gutiérrez
 * Materia:     Algoritmos y Estructuras de Datos
 * Institución: Unidad Profesional Interdisciplinaria de Ingeniería
 *              "Alejo Peralta" Puebla (UPIIP - IPN)
 * Descripción: Ejemplos prácticos de operaciones fundamentales vistas en clase:
 *              1. Creación dinámica de nodos en el Heap (crear_nodo)
 *              2. Inserción al inicio O(1) (comportamiento Pila / Stack: push)
 *              3. Inserción al final O(n) (comportamiento Cola / Lista: append)
 *              4. Búsqueda secuencial O(n) (BuscarLista vista en clase)
 *              5. Eliminación del primer nodo O(1) (pop) y por valor O(n)
 *              6. Liberación completa de memoria dinámica
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int a;
    double b;
    struct node *next;
} node_t;

/* --------------------------------------------------------------------------
 * Función: crear_nodo
 * Reserva un nuevo nodo en el Heap mediante malloc() e inicializa sus campos.
 * -------------------------------------------------------------------------- */
node_t *crear_nodo(int a, double b) {
    node_t *nuevo = (node_t *)malloc(sizeof(node_t));
    if (nuevo == NULL) {
        fprintf(stderr, "Error: No se pudo asignar memoria con malloc().\n");
        exit(EXIT_FAILURE);
    }
    nuevo->a = a;
    nuevo->b = b;
    nuevo->next = NULL;
    return nuevo;
}

/* --------------------------------------------------------------------------
 * Ejemplo 1: Inserción al inicio (Push en Pila / Cabeza de Lista) - O(1)
 * -------------------------------------------------------------------------- */
void insertar_inicio(node_t **first_ptr, int a, double b) {
    node_t *nuevo = crear_nodo(a, b);
    nuevo->next = *first_ptr;
    *first_ptr = nuevo;
}

/* --------------------------------------------------------------------------
 * Ejemplo 2: Inserción al final de la lista - O(n)
 * -------------------------------------------------------------------------- */
void insertar_final(node_t **first_ptr, int a, double b) {
    node_t *nuevo = crear_nodo(a, b);
    if (*first_ptr == NULL) {
        *first_ptr = nuevo;
        return;
    }
    node_t *ptr = *first_ptr;
    while (ptr->next != NULL) {
        ptr = ptr->next;
    }
    ptr->next = nuevo;
}

/* --------------------------------------------------------------------------
 * Ejemplo 3: Búsqueda secuencial vista en clase (BuscarLista) - O(n)
 * Recorre desde first_ptr hasta encontrar ptr->a == x o llegar a NULL.
 * -------------------------------------------------------------------------- */
node_t *BuscarLista(node_t *first_ptr, int x) {
    node_t *ptr = first_ptr;
    while (ptr != NULL) {
        if (ptr->a == x) {
            return ptr; /* Retorna dirección del nodo encontrado */
        }
        ptr = ptr->next; /* Avanza al siguiente nodo */
    }
    return NULL; /* Valor no encontrado en la lista */
}

/* --------------------------------------------------------------------------
 * Ejemplo 4: Eliminación al inicio (Pop en Pila / Stack) - O(1)
 * -------------------------------------------------------------------------- */
int eliminar_inicio(node_t **first_ptr, int *a_out, double *b_out) {
    if (*first_ptr == NULL) {
        return 0; /* Lista vacía */
    }
    node_t *temp = *first_ptr;
    if (a_out) *a_out = temp->a;
    if (b_out) *b_out = temp->b;

    *first_ptr = temp->next;
    free(temp);
    return 1;
}

/* --------------------------------------------------------------------------
 * Función auxiliar: Imprimir lista completa con formato visual
 * -------------------------------------------------------------------------- */
void imprimir_lista(const char *titulo, node_t *first_ptr) {
    printf("\n--- %s ---\n", titulo);
    printf("first_ptr -> ");
    for (node_t *ptr = first_ptr; ptr != NULL; ptr = ptr->next) {
        printf("[a=%d | b=%.1f] -> ", ptr->a, ptr->b);
    }
    printf("NULL\n");
}

/* --------------------------------------------------------------------------
 * Liberación total de la lista en el Heap
 * -------------------------------------------------------------------------- */
void liberar_lista(node_t **first_ptr) {
    node_t *actual = *first_ptr;
    while (actual != NULL) {
        node_t *siguiente = actual->next;
        free(actual);
        actual = siguiente;
    }
    *first_ptr = NULL;
}

int main(void) {
    node_t *first_ptr = NULL;

    /* 1. Construcción de la lista de la traza vista en clase: [16, 5.5] -> [21, 3.5] -> [30, 7.5] */
    insertar_final(&first_ptr, 16, 5.5);
    insertar_final(&first_ptr, 21, 3.5);
    insertar_final(&first_ptr, 30, 7.5);
    imprimir_lista("Ejemplo A: Lista inicial (traza de clase)", first_ptr);

    /* 2. Prueba de BuscarLista con un valor existente (x = 21) y uno inexistente (x = 5) */
    int objetivos[] = {21, 5};
    for (int i = 0; i < 2; i++) {
        int x = objetivos[i];
        node_t *encontrado = BuscarLista(first_ptr, x);
        if (encontrado != NULL) {
            printf("[BuscarLista x=%d] ENCONTRADO en %p -> (a=%d, b=%.1f)\n",
                   x, (void *)encontrado, encontrado->a, encontrado->b);
        } else {
            printf("[BuscarLista x=%d] NO ENCONTRADO (retorno NULL)\n", x);
        }
    }

    /* 3. Inserción al inicio O(1) (Comportamiento de Pila / Stack: Push) */
    insertar_inicio(&first_ptr, 99, 1.25);
    imprimir_lista("Ejemplo B: Tras insertar_inicio (Push a=99, b=1.25) en O(1)", first_ptr);

    /* 4. Extracción al inicio O(1) (Comportamiento de Pila / Stack: Pop) */
    int a_extraido = 0;
    double b_extraido = 0.0;
    if (eliminar_inicio(&first_ptr, &a_extraido, &b_extraido)) {
        printf("\n[Pop / eliminar_inicio] Nodo extraido: a=%d, b=%.2f\n", a_extraido, b_extraido);
    }
    imprimir_lista("Ejemplo C: Lista tras eliminar_inicio (Pop) en O(1)", first_ptr);

    /* 5. Liberar toda la memoria reservada */
    liberar_lista(&first_ptr);
    imprimir_lista("Ejemplo D: Lista tras liberar_lista()", first_ptr);

    return 0;
}
