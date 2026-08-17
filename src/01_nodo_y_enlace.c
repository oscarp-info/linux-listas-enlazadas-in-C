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

int main(void)
{
    /* Una lista vacía no tiene primer nodo. */
    NODO *head = NULL;

    /* nodo se reutiliza para crear cada nuevo nodo. */
    NODO *nodo = malloc(sizeof *nodo);

    printf("Estado inicial: head -> NULL\n\n");

    if (nodo == NULL) {
        fprintf(stderr, "No se pudo reservar memoria.\n");
        return EXIT_FAILURE;
    }

    /* Paso 1: crear el primer nodo. */
    nodo->data = (DATA){1, "Ana"};
    nodo->next = NULL;

    /* Como es el primer nodo, pasa a ser la cabeza de la lista. */
    head = nodo;

    printf("Paso 1: se inserto el primer nodo.\n");
    printf("head -> [id=%d, nombre=%s, next=NULL]\n\n",
           head->data.id, head->data.nombre);

    /* Paso 2: reutilizar nodo para crear el segundo nodo. */
    nodo = malloc(sizeof *nodo);

    if (nodo == NULL) {
        fprintf(stderr, "No se pudo reservar memoria.\n");
        free(head);
        return EXIT_FAILURE;
    }

    /* Paso 3: cargar el segundo nodo. */
    nodo->data = (DATA){2, "Bruno"};
    nodo->next = NULL;

    printf("Paso 2: se creo el segundo nodo, todavia separado.\n");
    printf("Segundo nodo: [id=%d, nombre=%s, next=NULL]\n\n",
           nodo->data.id, nodo->data.nombre);

    /* Paso 4: enlazar el último nodo existente con el nuevo nodo. */
    head->next = nodo;

    printf("Paso 3: se enlazo el primer nodo con el segundo.\n");
    printf("head -> [id=%d, nombre=%s] -> [id=%d, nombre=%s] -> NULL\n",
           head->data.id, head->data.nombre,
           head->next->data.id, head->next->data.nombre);

    free(head->next);
    free(head);

    return EXIT_SUCCESS;
}
