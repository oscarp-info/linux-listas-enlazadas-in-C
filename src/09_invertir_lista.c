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
void invertir_lista(NODO **head);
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

    printf("Lista original:\n");
    imprimir_lista(head);

    invertir_lista(&head);

    printf("Lista invertida:\n");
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

void invertir_lista(NODO **head)
{
    NODO *anterior = NULL;
    NODO *actual = *head;

    while (actual != NULL) {
        /* Guardar el enlace original antes de reemplazarlo. */
        NODO *siguiente = actual->next;

        /* Invertir el enlace del nodo actual. */
        actual->next = anterior;

        /* Avanzar los dos punteros de trabajo. */
        anterior = actual;
        actual = siguiente;
    }

    /* El antiguo ultimo nodo es ahora el primero. */
    *head = anterior;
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
