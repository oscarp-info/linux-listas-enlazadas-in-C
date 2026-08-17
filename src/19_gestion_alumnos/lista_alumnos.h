#ifndef LISTA_ALUMNOS_H
#define LISTA_ALUMNOS_H

#include <stddef.h>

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

typedef enum {
    ALTA_OK,
    ALTA_ID_DUPLICADO,
    ALTA_SIN_MEMORIA
} ResultadoAlta;

typedef enum {
    ARCHIVO_OK,
    ARCHIVO_ERROR_APERTURA,
    ARCHIVO_ERROR_ESCRITURA,
    ARCHIVO_ERROR_FORMATO,
    ARCHIVO_ERROR_MEMORIA,
    ARCHIVO_ERROR_ID_DUPLICADO
} ResultadoArchivo;

ResultadoAlta alta_alumno(NODO **head, DATA alumno);
int baja_alumno(NODO **head, int id);
int actualizar_nota(NODO *head, int id, float nueva_nota);
const NODO *buscar_por_id(const NODO *head, int id);
void imprimir_alumnos(const NODO *head);
float promedio_notas(const NODO *head);
void mostrar_aprobados(const NODO *head, float nota_minima);
ResultadoArchivo guardar_base_binaria(const NODO *head, const char *ruta);
ResultadoArchivo cargar_base_binaria(NODO **head, const char *ruta);
ResultadoArchivo importar_desde_csv(NODO **head, const char *ruta);
ResultadoArchivo exportar_a_csv(const NODO *head, const char *ruta);
void liberar_lista(NODO **head);

#endif
