#include "lista_alumnos.h"

#include <stdio.h>
#include <stdlib.h>

static NODO *crear_nodo(DATA data)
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

ResultadoAlta alta_alumno(NODO **head, DATA alumno)
{
    if (buscar_por_id(*head, alumno.id) != NULL) {
        return ALTA_ID_DUPLICADO;
    }

    NODO *nuevo = crear_nodo(alumno);

    if (nuevo == NULL) {
        return ALTA_SIN_MEMORIA;
    }

    if (*head == NULL) {
        *head = nuevo;
        return ALTA_OK;
    }

    NODO *actual = *head;

    while (actual->next != NULL) {
        actual = actual->next;
    }

    actual->next = nuevo;
    return ALTA_OK;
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

int actualizar_nota(NODO *head, int id, float nueva_nota)
{
    NODO *actual = head;

    while (actual != NULL) {
        if (actual->data.id == id) {
            actual->data.nota = nueva_nota;
            return 1;
        }

        actual = actual->next;
    }

    return 0;
}

void imprimir_alumnos(const NODO *head)
{
    const NODO *actual = head;

    if (actual == NULL) {
        printf("No hay alumnos cargados.\n");
        return;
    }

    printf("\n%-5s %-20s %s\n", "ID", "Nombre", "Nota");
    printf("--------------------------------------\n");

    while (actual != NULL) {
        printf("%-5d %-20s %.2f\n", actual->data.id,
               actual->data.nombre, actual->data.nota);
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

    return cantidad == 0 ? 0.0f : suma / (float)cantidad;
}

void mostrar_aprobados(const NODO *head, float nota_minima)
{
    const NODO *actual = head;
    int hay_aprobados = 0;

    printf("Alumnos con nota mayor o igual a %.2f:\n", nota_minima);

    while (actual != NULL) {
        if (actual->data.nota >= nota_minima) {
            printf("  %s (ID %d, nota %.2f)\n", actual->data.nombre,
                   actual->data.id, actual->data.nota);
            hay_aprobados = 1;
        }

        actual = actual->next;
    }

    if (!hay_aprobados) {
        printf("  No hay alumnos aprobados.\n");
    }
}

ResultadoArchivo guardar_base_binaria(const NODO *head, const char *ruta)
{
    FILE *archivo = fopen(ruta, "wb");

    if (archivo == NULL) {
        return ARCHIVO_ERROR_APERTURA;
    }

    for (const NODO *actual = head; actual != NULL; actual = actual->next) {
        if (fwrite(&actual->data, sizeof actual->data, 1, archivo) != 1) {
            fclose(archivo);
            return ARCHIVO_ERROR_ESCRITURA;
        }
    }

    if (fclose(archivo) != 0) {
        return ARCHIVO_ERROR_ESCRITURA;
    }

    return ARCHIVO_OK;
}

ResultadoArchivo cargar_base_binaria(NODO **head, const char *ruta)
{
    FILE *archivo = fopen(ruta, "rb");

    if (archivo == NULL) {
        return ARCHIVO_ERROR_APERTURA;
    }

    NODO *temporal = NULL;
    DATA alumno;

    while (fread(&alumno, sizeof alumno, 1, archivo) == 1) {
        ResultadoAlta resultado = alta_alumno(&temporal, alumno);

        if (resultado == ALTA_SIN_MEMORIA) {
            fclose(archivo);
            liberar_lista(&temporal);
            return ARCHIVO_ERROR_MEMORIA;
        }

        if (resultado == ALTA_ID_DUPLICADO) {
            fclose(archivo);
            liberar_lista(&temporal);
            return ARCHIVO_ERROR_ID_DUPLICADO;
        }
    }

    if (!feof(archivo)) {
        fclose(archivo);
        liberar_lista(&temporal);
        return ARCHIVO_ERROR_FORMATO;
    }

    fclose(archivo);
    liberar_lista(head);
    *head = temporal;

    return ARCHIVO_OK;
}

ResultadoArchivo exportar_a_csv(const NODO *head, const char *ruta)
{
    FILE *archivo = fopen(ruta, "w");

    if (archivo == NULL) {
        return ARCHIVO_ERROR_APERTURA;
    }

    for (const NODO *actual = head; actual != NULL; actual = actual->next) {
        if (fprintf(archivo, "%d;%s;%.2f\n", actual->data.id,
                    actual->data.nombre, actual->data.nota) < 0) {
            fclose(archivo);
            return ARCHIVO_ERROR_ESCRITURA;
        }
    }

    if (fclose(archivo) != 0) {
        return ARCHIVO_ERROR_ESCRITURA;
    }

    return ARCHIVO_OK;
}

ResultadoArchivo importar_desde_csv(NODO **head, const char *ruta)
{
    FILE *archivo = fopen(ruta, "r");

    if (archivo == NULL) {
        return ARCHIVO_ERROR_APERTURA;
    }

    NODO *temporal = NULL;
    char linea[128];

    while (fgets(linea, sizeof linea, archivo) != NULL) {
        DATA alumno;
        char caracter_extra;
        int campos = sscanf(linea, " %d ; %49[^;] ; %f %c", &alumno.id,
                            alumno.nombre, &alumno.nota, &caracter_extra);

        if (campos != 3 || alumno.nombre[0] == '\0') {
            fclose(archivo);
            liberar_lista(&temporal);
            return ARCHIVO_ERROR_FORMATO;
        }

        ResultadoAlta resultado = alta_alumno(&temporal, alumno);

        if (resultado == ALTA_SIN_MEMORIA) {
            fclose(archivo);
            liberar_lista(&temporal);
            return ARCHIVO_ERROR_MEMORIA;
        }

        if (resultado == ALTA_ID_DUPLICADO) {
            fclose(archivo);
            liberar_lista(&temporal);
            return ARCHIVO_ERROR_ID_DUPLICADO;
        }
    }

    if (ferror(archivo)) {
        fclose(archivo);
        liberar_lista(&temporal);
        return ARCHIVO_ERROR_FORMATO;
    }

    fclose(archivo);
    liberar_lista(head);
    *head = temporal;

    return ARCHIVO_OK;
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
