#include "linked_list.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>

static bool double_eq(double x, double y) {
    return fabs(x - y) < 1e-9;
}

static void test_lista_vacia(void) {
    node_t *head = NULL;
    int a_out = -1;
    double b_out = -1.0;

    assert(longitud_lista(head) == 0);
    assert(buscar_lista(head, 42) == NULL);
    assert(!eliminar_inicio(&head, &a_out, &b_out));
    assert(a_out == -1 && double_eq(b_out, -1.0));
    assert(!eliminar_por_valor(&head, 42));

    invertir_lista(&head);
    assert(head == NULL);

    liberar_lista(&head);
    assert(head == NULL);

    /* Proteccion contra puntero head == NULL */
    assert(!insertar_inicio(NULL, 1, 1.0));
    assert(!insertar_final(NULL, 1, 1.0));
    assert(!eliminar_inicio(NULL, NULL, NULL));
    assert(!eliminar_por_valor(NULL, 1));
    invertir_lista(NULL);
    liberar_lista(NULL);
}

static void test_un_solo_nodo(void) {
    node_t *head = NULL;
    assert(insertar_inicio(&head, 10, 2.5));
    assert(longitud_lista(head) == 1);

    node_t *found = buscar_lista(head, 10);
    assert(found != NULL && found == head);
    assert(found->a == 10 && double_eq(found->b, 2.5));
    assert(buscar_lista(head, 99) == NULL);

    invertir_lista(&head);
    assert(head != NULL && head->a == 10 && head->next == NULL);

    assert(!eliminar_por_valor(&head, 999));
    assert(longitud_lista(head) == 1);

    assert(eliminar_por_valor(&head, 10));
    assert(head == NULL);
    assert(longitud_lista(head) == 0);
}

static void test_insercion_y_eliminacion_extremos(void) {
    node_t *head = NULL;

    /* Insercion al final sobre lista vacia y no vacia */
    assert(insertar_final(&head, 10, 1.1));
    assert(insertar_final(&head, 20, 2.2));
    assert(insertar_inicio(&head, 5, 0.5));
    assert(insertar_final(&head, 30, 3.3));

    /* Orden esperado: 5 -> 10 -> 20 -> 30 */
    assert(longitud_lista(head) == 4);
    assert(head->a == 5);
    assert(head->next->a == 10);
    assert(head->next->next->a == 20);
    assert(head->next->next->next->a == 30);
    assert(head->next->next->next->next == NULL);

    /* Eliminacion al inicio con punteros de salida */
    int a_out = 0;
    double b_out = 0.0;
    assert(eliminar_inicio(&head, &a_out, &b_out));
    assert(a_out == 5 && double_eq(b_out, 0.5));
    assert(longitud_lista(head) == 3);
    assert(head->a == 10);

    /* Eliminacion al inicio con punteros de salida NULL */
    assert(eliminar_inicio(&head, NULL, NULL));
    assert(longitud_lista(head) == 2);
    assert(head->a == 20);

    liberar_lista(&head);
    assert(head == NULL);
    assert(longitud_lista(head) == 0);
}

static void test_eliminar_por_valor(void) {
    node_t *head = NULL;
    assert(insertar_final(&head, 10, 1.0));
    assert(insertar_final(&head, 20, 2.0));
    assert(insertar_final(&head, 30, 3.0));
    assert(insertar_final(&head, 40, 4.0));
    assert(insertar_final(&head, 50, 5.0));

    /* Inexistente */
    assert(!eliminar_por_valor(&head, 999));
    assert(longitud_lista(head) == 5);

    /* Al inicio (10) */
    assert(eliminar_por_valor(&head, 10));
    assert(longitud_lista(head) == 4);
    assert(head->a == 20);
    assert(buscar_lista(head, 10) == NULL);

    /* En medio (30) */
    assert(eliminar_por_valor(&head, 30));
    assert(longitud_lista(head) == 3);
    assert(head->a == 20 && head->next->a == 40 && head->next->next->a == 50);
    assert(buscar_lista(head, 30) == NULL);

    /* Al final (50) */
    assert(eliminar_por_valor(&head, 50));
    assert(longitud_lista(head) == 2);
    assert(head->a == 20 && head->next->a == 40 && head->next->next == NULL);
    assert(buscar_lista(head, 50) == NULL);

    /* Eliminar restantes */
    assert(eliminar_por_valor(&head, 40));
    assert(eliminar_por_valor(&head, 20));
    assert(head == NULL);
    assert(longitud_lista(head) == 0);
}

static void test_invertir_lista(void) {
    node_t *head = NULL;
    for (int i = 1; i <= 5; i++) {
        assert(insertar_final(&head, i * 10, (double)i * 1.5));
    }

    invertir_lista(&head);
    assert(longitud_lista(head) == 5);

    const node_t *ptr = head;
    for (int i = 5; i >= 1; i--) {
        assert(ptr != NULL);
        assert(ptr->a == i * 10);
        assert(double_eq(ptr->b, (double)i * 1.5));
        ptr = ptr->next;
    }
    assert(ptr == NULL);

    /* Invertir dos veces restaura el orden original */
    invertir_lista(&head);
    ptr = head;
    for (int i = 1; i <= 5; i++) {
        assert(ptr != NULL);
        assert(ptr->a == i * 10);
        ptr = ptr->next;
    }
    assert(ptr == NULL);

    liberar_lista(&head);
    assert(head == NULL);
}

static void test_liberacion_completa(void) {
    node_t *head = NULL;
    for (int i = 0; i < 1000; i++) {
        assert(insertar_inicio(&head, i, (double)i * 0.25));
    }
    assert(longitud_lista(head) == 1000);
    liberar_lista(&head);
    assert(head == NULL);
    assert(longitud_lista(head) == 0);
}

int main(void) {
    test_lista_vacia();
    test_un_solo_nodo();
    test_insercion_y_eliminacion_extremos();
    test_eliminar_por_valor();
    test_invertir_lista();
    test_liberacion_completa();

    printf("Todas las pruebas unitarias pasaron correctamente.\n");
    return 0;
}
