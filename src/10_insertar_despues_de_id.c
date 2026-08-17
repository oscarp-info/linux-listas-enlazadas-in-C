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
NODO *buscar_por_id(NODO *head, int id);
int insertar_despues_de_id(NODO *head, int id_referencia, DATA data);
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

    printf("Lista inicial:\n");
    imprimir_lista(head);

    DATA diego = {4, "Diego"};

    if (insertar_despues_de_id(head, 2, diego)) {
        printf("Se inserto a Diego despues del id 2.\n");
    }
    imprimir_lista(head);

    DATA elena = {5, "Elena"};

    if (!insertar_despues_de_id(head, 99, elena)) {
        printf("No se encontro el id 99: no se inserto a Elena.\n");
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

NODO *buscar_por_id(NODO *head, int id)
{
    NODO *actual = head;

    while (actual != NULL) {
        if (actual->data.id == id) {
            return actual;
        }

        actual = actual->next;
    }

    return NULL;
}

int insertar_despues_de_id(NODO *head, int id_referencia, DATA data)
{
    NODO *referencia = buscar_por_id(head, id_referencia);

    if (referencia == NULL) {
        return 0;
    }

    NODO *nuevo = crear_nodo(data);

    if (nuevo == NULL) {
        return 0;
    }

    nuevo->next = referencia->next;
    referencia->next = nuevo;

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
