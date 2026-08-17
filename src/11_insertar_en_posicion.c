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
int insertar_en_posicion(NODO **head, DATA data, size_t posicion);
void imprimir_lista(const NODO *head);
void liberar_lista(NODO **head);

int main(void)
{
    NODO *head = NULL;

    DATA ana = {1, "Ana"};
    DATA carla = {3, "Carla"};
    DATA bruno = {2, "Bruno"};
    DATA diego = {4, "Diego"};

    if (!insertar_en_posicion(&head, ana, 0)) {
        fprintf(stderr, "No se pudo insertar a Ana.\n");
        return EXIT_FAILURE;
    }
    printf("Insertar Ana en la posicion 0:\n");
    imprimir_lista(head);

    if (!insertar_en_posicion(&head, carla, 1)) {
        fprintf(stderr, "No se pudo insertar a Carla.\n");
        liberar_lista(&head);
        return EXIT_FAILURE;
    }
    printf("Insertar Carla en la posicion 1:\n");
    imprimir_lista(head);

    if (!insertar_en_posicion(&head, bruno, 1)) {
        fprintf(stderr, "No se pudo insertar a Bruno.\n");
        liberar_lista(&head);
        return EXIT_FAILURE;
    }
    printf("Insertar Bruno en la posicion 1:\n");
    imprimir_lista(head);

    if (!insertar_en_posicion(&head, diego, 10)) {
        printf("No se pudo insertar a Diego en la posicion 10.\n");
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

int insertar_en_posicion(NODO **head, DATA data, size_t posicion)
{
    /* La posición 0 se inserta antes del primer nodo actual. */
    if (posicion == 0) {
        NODO *nuevo = crear_nodo(data);

        if (nuevo == NULL) {
            return 0;
        }

        nuevo->next = *head;
        *head = nuevo;
        return 1;
    }

    /* Buscar el nodo que quedará inmediatamente antes del nuevo. */
    NODO *anterior = *head;

    for (size_t indice = 1; indice < posicion && anterior != NULL; indice++) {
        anterior = anterior->next;
    }

    /* La posición no existe si no se pudo llegar al nodo anterior. */
    if (anterior == NULL) {
        return 0;
    }

    NODO *nuevo = crear_nodo(data);

    if (nuevo == NULL) {
        return 0;
    }

    nuevo->next = anterior->next;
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
