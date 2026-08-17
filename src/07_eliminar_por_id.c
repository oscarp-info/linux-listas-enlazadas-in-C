#include <stdio.h>
#include <stdlib.h>

#define NOMBRE_MAX 50

typedef struct {
    int id;
    char nombre[NOMBRE_MAX];
} DATA;

typedef struct Nodo {
    DATA data;
    struct Nodo *next;
} NODO;

NODO *crear_nodo(DATA data);
int insertar_final(NODO **head, DATA data);
int eliminar_primero(NODO **head);
int eliminar_por_id(NODO **head, int id);
void imprimir_lista(const NODO *head);
void liberar_lista(NODO **head);

int main(void)
{
    NODO *head = NULL;
    DATA datos[] = {
        {1, "Ana"},
        {2, "Bruno"},
        {3, "Carla"}
    };
    int ids_a_eliminar[] = {2, 1, 99, 3};
    size_t cantidad_datos = sizeof datos / sizeof datos[0];
    size_t cantidad_eliminaciones = sizeof ids_a_eliminar / sizeof ids_a_eliminar[0];

    for (size_t i = 0; i < cantidad_datos; i++) {
        if (!insertar_final(&head, datos[i])) {
            fprintf(stderr, "No se pudo reservar memoria.\n");
            liberar_lista(&head);
            return EXIT_FAILURE;
        }
    }

    printf("Lista inicial:\n");
    imprimir_lista(head);

    for (size_t i = 0; i < cantidad_eliminaciones; i++) {
        int id = ids_a_eliminar[i];

        if (eliminar_por_id(&head, id)) {
            printf("Se elimino el id %d.\n", id);
        } else {
            printf("El id %d no existe.\n", id);
        }

        imprimir_lista(head);
    }

    liberar_lista(&head);
    return EXIT_SUCCESS;
}

NODO *crear_nodo(DATA data)
{
    NODO *nuevo = malloc(sizeof *nuevo);

    if (nuevo == NULL) {
        return NULL;
    }

    nuevo->data = data;
    nuevo->next = NULL;

    return nuevo;
}

int insertar_final(NODO **head, DATA data)
{
    NODO *nuevo = crear_nodo(data);

    if (nuevo == NULL) {
        return 0;
    }

    if (*head == NULL) {
        *head = nuevo;
        return 1;
    }

    NODO *actual = *head;

    while (actual->next != NULL) {
        actual = actual->next;
    }

    actual->next = nuevo;
    return 1;
}

int eliminar_primero(NODO **head)
{
    if (*head == NULL) {
        return 0;
    }

    NODO *eliminado = *head;
    *head = eliminado->next;
    free(eliminado);

    return 1;
}

int eliminar_por_id(NODO **head, int id)
{
    if (*head == NULL) {
        return 0;
    }

    if ((*head)->data.id == id) {
        return eliminar_primero(head);
    }

    NODO *anterior = *head;
    NODO *actual = anterior->next;

    while (actual != NULL) {
        if (actual->data.id == id) {
            anterior->next = actual->next;
            free(actual);
            return 1;
        }

        anterior = actual;
        actual = actual->next;
    }

    return 0;
}

void imprimir_lista(const NODO *head)
{
    const NODO *actual = head;

    printf("Lista: ");

    while (actual != NULL) {
        printf("[%d, %s] -> ", actual->data.id, actual->data.nombre);
        actual = actual->next;
    }

    printf("NULL\n");
}

void liberar_lista(NODO **head)
{
    while (eliminar_primero(head)) {
        /* eliminar_primero libera un nodo en cada vuelta. */
    }
}
