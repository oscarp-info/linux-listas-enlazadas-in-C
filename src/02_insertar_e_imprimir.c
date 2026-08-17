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
    size_t cantidad = sizeof datos / sizeof datos[0];

    for (size_t i = 0; i < cantidad; i++) {
        if (!insertar_final(&head, datos[i])) {
            fprintf(stderr, "No se pudo reservar memoria.\n");
            liberar_lista(&head);
            return EXIT_FAILURE;
        }
    }

    imprimir_lista(head);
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

/* Inserta un nodo al final. Devuelve 1 si tuvo exito y 0 si fallo malloc. */
int insertar_final(NODO **head, DATA data)
{
    NODO *nuevo = crear_nodo(data);

    if (nuevo == NULL) {
        return 0;
    }

    /* Si la lista estaba vacia, el nuevo nodo pasa a ser la cabeza. */
    if (*head == NULL) {
        *head = nuevo;
        return 1;
    }

    /* Buscar el ultimo nodo de la lista. */
    NODO *actual = *head;

    while (actual->next != NULL) {
        actual = actual->next;
    }

    actual->next = nuevo;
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
