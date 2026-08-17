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
int push(NODO **top, DATA data);
int pop(NODO **top, DATA *dato_extraido);
void imprimir_pila(const NODO *top);
void liberar_pila(NODO **top);

int main(void)
{
    NODO *top = NULL;
    DATA tareas[] = {
        {1, "Leer"},
        {2, "Resolver"},
        {3, "Entregar"}
    };
    size_t cantidad = sizeof tareas / sizeof tareas[0];

    for (size_t i = 0; i < cantidad; i++) {
        if (!push(&top, tareas[i])) {
            fprintf(stderr, "No se pudo agregar una tarea a la pila.\n");
            liberar_pila(&top);
            return EXIT_FAILURE;
        }
    }

    printf("Pila despues de los push:\n");
    imprimir_pila(top);

    DATA tarea_extraida;

    while (pop(&top, &tarea_extraida)) {
        printf("pop: [%d, %s]\n", tarea_extraida.id, tarea_extraida.nombre);
        imprimir_pila(top);
    }

    printf("La pila esta vacia: no se puede hacer pop.\n");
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

int push(NODO **top, DATA data)
{
    NODO *nuevo = crear_nodo(data);

    if (nuevo == NULL) {
        return 0;
    }

    nuevo->next = *top;
    *top = nuevo;

    return 1;
}

int pop(NODO **top, DATA *dato_extraido)
{
    if (*top == NULL) {
        return 0;
    }

    NODO *eliminado = *top;

    if (dato_extraido != NULL) {
        *dato_extraido = eliminado->data;
    }

    *top = eliminado->next;
    free(eliminado);

    return 1;
}

void imprimir_pila(const NODO *top)
{
    const NODO *actual = top;

    printf("TOP -> ");

    while (actual != NULL) {
        printf("[%d, %s] -> ", actual->data.id, actual->data.nombre);
        actual = actual->next;
    }

    printf("NULL\n");
}

void liberar_pila(NODO **top)
{
    while (pop(top, NULL)) {
        /* pop libera un nodo en cada vuelta. */
    }
}
