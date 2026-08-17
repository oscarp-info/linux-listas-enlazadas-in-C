#include <stdio.h>
#include <stdlib.h>

#define NOMBRE_MAX 50

typedef struct {
    int id;
    char nombre[NOMBRE_MAX];
    float nota;
} DATA;

typedef struct Nodo {
    DATA data;
    struct Nodo *next;
} NODO;

NODO *crear_nodo(DATA data);
int insertar_final(NODO **head, DATA data);
float sumar_notas(const NODO *head);
void imprimir_lista(const NODO *head);
void liberar_lista(NODO **head);

int main(void)
{
    NODO *head = NULL;
    DATA alumnos[] = {
        {1, "Ana", 8.5f},
        {2, "Bruno", 6.0f},
        {3, "Carla", 9.0f}
    };
    size_t cantidad = sizeof alumnos / sizeof alumnos[0];

    for (size_t i = 0; i < cantidad; i++) {
        if (!insertar_final(&head, alumnos[i])) {
            fprintf(stderr, "No se pudo reservar memoria.\n");
            liberar_lista(&head);
            return EXIT_FAILURE;
        }
    }

    imprimir_lista(head);
    printf("Suma de notas: %.2f\n", sumar_notas(head));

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

float sumar_notas(const NODO *head)
{
    float suma = 0.0f;
    const NODO *actual = head;

    while (actual != NULL) {
        suma += actual->data.nota;
        actual = actual->next;
    }

    return suma;
}

void imprimir_lista(const NODO *head)
{
    const NODO *actual = head;

    printf("Lista de alumnos:\n");

    while (actual != NULL) {
        printf("  [%d, %s, nota %.2f]\n",
               actual->data.id, actual->data.nombre, actual->data.nota);
        actual = actual->next;
    }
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
