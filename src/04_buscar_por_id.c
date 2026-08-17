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
const NODO *buscar_por_id(const NODO *head, int id);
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

    int ids_a_buscar[] = {2, 99};
    size_t cantidad_busquedas = sizeof ids_a_buscar / sizeof ids_a_buscar[0];

    for (size_t i = 0; i < cantidad_busquedas; i++) {
        const NODO *encontrado = buscar_por_id(head, ids_a_buscar[i]);

        if (encontrado == NULL) {
            printf("Id %d: no encontrado.\n", ids_a_buscar[i]);
        } else {
            printf("Id %d: encontrado: %s.\n",
                   encontrado->data.id, encontrado->data.nombre);
        }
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

const NODO *buscar_por_id(const NODO *head, int id)
{
    const NODO *actual = head;

    while (actual != NULL) {
        if (actual->data.id == id) {
            return actual;
        }

        actual = actual->next;
    }

    return NULL;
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
