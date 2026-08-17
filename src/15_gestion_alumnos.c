#include <stdio.h>
#include <stdlib.h>

#define NOMBRE_MAX 50
#define NOTA_APROBACION 6.0f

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
const NODO *buscar_por_id(const NODO *head, int id);
int alta_alumno(NODO **head, DATA alumno);
int baja_alumno(NODO **head, int id);
void imprimir_alumnos(const NODO *head);
float promedio_notas(const NODO *head);
void mostrar_aprobados(const NODO *head, float nota_minima);
void liberar_lista(NODO **head);

int main(void)
{
    NODO *head = NULL;
    DATA alumnos[] = {
        {1, "Ana", 8.5f},
        {2, "Bruno", 4.0f},
        {3, "Carla", 6.0f}
    };
    size_t cantidad = sizeof alumnos / sizeof alumnos[0];

    for (size_t i = 0; i < cantidad; i++) {
        if (!alta_alumno(&head, alumnos[i])) {
            fprintf(stderr, "No se pudo dar de alta a %s.\n", alumnos[i].nombre);
            liberar_lista(&head);
            return EXIT_FAILURE;
        }
    }

    printf("Alumnos dados de alta:\n");
    imprimir_alumnos(head);

    const NODO *encontrado = buscar_por_id(head, 2);

    if (encontrado != NULL) {
        printf("Consulta del id 2: %s, nota %.2f.\n\n",
               encontrado->data.nombre, encontrado->data.nota);
    }

    printf("Promedio de notas: %.2f\n\n", promedio_notas(head));
    mostrar_aprobados(head, NOTA_APROBACION);

    if (baja_alumno(&head, 2)) {
        printf("\nSe dio de baja a Bruno (id 2).\n");
    }
    imprimir_alumnos(head);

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

int alta_alumno(NODO **head, DATA alumno)
{
    if (buscar_por_id(*head, alumno.id) != NULL) {
        return 0;
    }

    NODO *nuevo = crear_nodo(alumno);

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

int baja_alumno(NODO **head, int id)
{
    if (*head == NULL) {
        return 0;
    }

    if ((*head)->data.id == id) {
        NODO *eliminado = *head;
        *head = eliminado->next;
        free(eliminado);
        return 1;
    }

    NODO *anterior = *head;
    NODO *actual = anterior->next;

    while (actual != NULL) {
        if (actual->data.id == id) {
            anterior->next = actual->next;
            free(actual);
            return 1;
        }

        anterior = actual;
        actual = actual->next;
    }

    return 0;
}

void imprimir_alumnos(const NODO *head)
{
    const NODO *actual = head;

    if (actual == NULL) {
        printf("  No hay alumnos.\n");
        return;
    }

    while (actual != NULL) {
        printf("  Id: %d | Nombre: %-10s | Nota: %.2f\n",
               actual->data.id, actual->data.nombre, actual->data.nota);
        actual = actual->next;
    }
}

float promedio_notas(const NODO *head)
{
    float suma = 0.0f;
    size_t cantidad = 0;
    const NODO *actual = head;

    while (actual != NULL) {
        suma += actual->data.nota;
        cantidad++;
        actual = actual->next;
    }

    if (cantidad == 0) {
        return 0.0f;
    }

    return suma / (float)cantidad;
}

void mostrar_aprobados(const NODO *head, float nota_minima)
{
    const NODO *actual = head;

    printf("Alumnos aprobados:\n");

    while (actual != NULL) {
        if (actual->data.nota >= nota_minima) {
            printf("  %s (nota %.2f)\n",
                   actual->data.nombre, actual->data.nota);
        }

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
