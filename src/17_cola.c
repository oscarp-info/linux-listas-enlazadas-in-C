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
int enqueue(NODO **front, NODO **rear, DATA data);
int dequeue(NODO **front, NODO **rear, DATA *dato_extraido);
void imprimir_cola(const NODO *front);
void liberar_cola(NODO **front, NODO **rear);

int main(void)
{
    NODO *front = NULL;
    NODO *rear = NULL;
    DATA tareas[] = {
        {1, "Leer"},
        {2, "Resolver"},
        {3, "Entregar"}
    };
    size_t cantidad = sizeof tareas / sizeof tareas[0];

    for (size_t i = 0; i < cantidad; i++) {
        if (!enqueue(&front, &rear, tareas[i])) {
            fprintf(stderr, "No se pudo agregar una tarea a la cola.\n");
            liberar_cola(&front, &rear);
            return EXIT_FAILURE;
        }
    }

    printf("Cola despues de los enqueue:\n");
    imprimir_cola(front);

    DATA tarea_extraida;

    while (dequeue(&front, &rear, &tarea_extraida)) {
        printf("dequeue: [%d, %s]\n",
               tarea_extraida.id, tarea_extraida.nombre);
        imprimir_cola(front);
    }

    printf("La cola esta vacia: no se puede hacer dequeue.\n");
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

int enqueue(NODO **front, NODO **rear, DATA data)
{
    NODO *nuevo = crear_nodo(data);

    if (nuevo == NULL) {
        return 0;
    }

    if (*rear == NULL) {
        *front = nuevo;
        *rear = nuevo;
        return 1;
    }

    (*rear)->next = nuevo;
    *rear = nuevo;

    return 1;
}

int dequeue(NODO **front, NODO **rear, DATA *dato_extraido)
{
    if (*front == NULL) {
        return 0;
    }

    NODO *eliminado = *front;

    if (dato_extraido != NULL) {
        *dato_extraido = eliminado->data;
    }

    *front = eliminado->next;

    /* Si se extrajo el último nodo, ambos extremos vuelven a NULL. */
    if (*front == NULL) {
        *rear = NULL;
    }

    free(eliminado);
    return 1;
}

void imprimir_cola(const NODO *front)
{
    const NODO *actual = front;

    printf("FRONT -> ");

    while (actual != NULL) {
        printf("[%d, %s] -> ", actual->data.id, actual->data.nombre);
        actual = actual->next;
    }

    printf("NULL <- REAR\n");
}

void liberar_cola(NODO **front, NODO **rear)
{
    while (dequeue(front, rear, NULL)) {
        /* dequeue libera un nodo en cada vuelta. */
    }
}
