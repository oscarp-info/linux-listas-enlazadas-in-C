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
int insertar_ordenado(NODO **head, DATA data);
void imprimir_lista(const NODO *head);
void liberar_lista(NODO **head);

int main(void)
{
    NODO *head = NULL;
    DATA datos[] = {
        {3, "Carla"},
        {1, "Ana"},
        {2, "Bruno"},
        {4, "Diego"}
    };
    size_t cantidad = sizeof datos / sizeof datos[0];

    for (size_t i = 0; i < cantidad; i++) {
        if (!insertar_ordenado(&head, datos[i])) {
            fprintf(stderr, "No se pudo reservar memoria.\n");
            liberar_lista(&head);
            return EXIT_FAILURE;
        }

        printf("Despues de insertar a %s (id %d):\n",
               datos[i].nombre, datos[i].id);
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

int insertar_ordenado(NODO **head, DATA data)
{
    NODO *nuevo = crear_nodo(data);

    if (nuevo == NULL) {
        return 0;
    }

    /* Lista vacia o nuevo id menor que el del primer nodo. */
    if (*head == NULL || data.id < (*head)->data.id) {
        nuevo->next = *head;
        *head = nuevo;
        return 1;
    }

    NODO *anterior = *head;
    NODO *actual = anterior->next;

    /* Avanzar mientras el nuevo id deba ir despues de actual. */
    while (actual != NULL && actual->data.id <= data.id) {
        anterior = actual;
        actual = actual->next;
    }

    nuevo->next = actual;
    anterior->next = nuevo;

    return 1;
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
    NODO *actual = *head;

    while (actual != NULL) {
        NODO *siguiente = actual->next;
        free(actual);
        actual = siguiente;
    }

    *head = NULL;
}
