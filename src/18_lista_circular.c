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
int insertar_final_circular(NODO **head, DATA data);
void imprimir_lista_circular(const NODO *head);
void liberar_lista_circular(NODO **head);

int main(void)
{
    NODO *head = NULL;
    DATA datos[] = {
        {1, "Ana"},
        {2, "Bruno"},
        {3, "Carla"}
    };
    size_t cantidad = sizeof datos / sizeof datos[0];

    for (size_t i = 0; i < cantidad; i++) {
        if (!insertar_final_circular(&head, datos[i])) {
            fprintf(stderr, "No se pudo reservar memoria.\n");
            liberar_lista_circular(&head);
            return EXIT_FAILURE;
        }

        printf("Despues de insertar a %s:\n", datos[i].nombre);
        imprimir_lista_circular(head);
    }

    liberar_lista_circular(&head);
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

int insertar_final_circular(NODO **head, DATA data)
{
    NODO *nuevo = crear_nodo(data);

    if (nuevo == NULL) {
        return 0;
    }

    /* El único nodo de una lista circular apunta a sí mismo. */
    if (*head == NULL) {
        nuevo->next = nuevo;
        *head = nuevo;
        return 1;
    }

    /* Buscar el último: su next vuelve a head. */
    NODO *ultimo = *head;

    while (ultimo->next != *head) {
        ultimo = ultimo->next;
    }

    nuevo->next = *head;
    ultimo->next = nuevo;

    return 1;
}

void imprimir_lista_circular(const NODO *head)
{
    if (head == NULL) {
        printf("Lista circular: vacia\n");
        return;
    }

    const NODO *actual = head;

    printf("HEAD -> ");

    do {
        printf("[%d, %s] -> ", actual->data.id, actual->data.nombre);
        actual = actual->next;
    } while (actual != head);

    printf("HEAD\n");
}

void liberar_lista_circular(NODO **head)
{
    if (*head == NULL) {
        return;
    }

    /* Romper el círculo para poder liberar como una lista simple. */
    NODO *ultimo = *head;

    while (ultimo->next != *head) {
        ultimo = ultimo->next;
    }

    ultimo->next = NULL;

    NODO *actual = *head;

    while (actual != NULL) {
        NODO *siguiente = actual->next;
        free(actual);
        actual = siguiente;
    }

    *head = NULL;
}
