#include "lista_alumnos.h"

#include <stdio.h>
#include <string.h>

#define ARCHIVO_BASE "data/alumnos.dat"
#define ARCHIVO_CSV "data/alumnos.csv"

static int leer_entero(const char *mensaje, int *valor);
static int leer_nota(const char *mensaje, float *nota);
static int leer_nombre(char nombre[NOMBRE_MAX]);
static void mostrar_menu(void);
static void informar_resultado_archivo(ResultadoArchivo resultado, const char *ruta);

int main(void)
{
    NODO *head = NULL;
    int opcion;

    do {
        mostrar_menu();

        if (!leer_entero("Opción: ", &opcion)) {
            printf("Ingresá una opción numérica válida.\n");
            continue;
        }

        switch (opcion) {
        case 1: {
            DATA alumno;

            if (!leer_entero("ID: ", &alumno.id) || !leer_nombre(alumno.nombre)
                || !leer_nota("Nota: ", &alumno.nota)) {
                printf("Datos inválidos. El nombre no puede estar vacío ni contener ';'.\n");
                break;
            }

            ResultadoAlta resultado = alta_alumno(&head, alumno);

            if (resultado == ALTA_OK) {
                printf("Alumno dado de alta.\n");
            } else if (resultado == ALTA_ID_DUPLICADO) {
                printf("Ya existe un alumno con ese ID.\n");
            } else {
                printf("No se pudo reservar memoria.\n");
            }
            break;
        }
        case 2:
            imprimir_alumnos(head);
            break;
        case 3: {
            int id;

            if (!leer_entero("ID a buscar: ", &id)) {
                printf("ID inválido.\n");
                break;
            }

            const NODO *encontrado = buscar_por_id(head, id);

            if (encontrado == NULL) {
                printf("No existe un alumno con ID %d.\n", id);
            } else {
                printf("Encontrado: %s, nota %.2f.\n",
                       encontrado->data.nombre, encontrado->data.nota);
            }
            break;
        }
        case 4: {
            int id;

            if (!leer_entero("ID a eliminar: ", &id)) {
                printf("ID inválido.\n");
            } else if (baja_alumno(&head, id)) {
                printf("Alumno dado de baja.\n");
            } else {
                printf("No existe un alumno con ID %d.\n", id);
            }
            break;
        }
        case 5: {
            int id;
            float nueva_nota;

            if (!leer_entero("ID a modificar: ", &id)
                || !leer_nota("Nueva nota: ", &nueva_nota)) {
                printf("Datos inválidos.\n");
            } else if (actualizar_nota(head, id, nueva_nota)) {
                printf("Nota actualizada.\n");
            } else {
                printf("No existe un alumno con ID %d.\n", id);
            }
            break;
        }
        case 6:
            if (head == NULL) {
                printf("No hay alumnos para consultar.\n");
            } else {
                printf("Promedio de notas: %.2f\n", promedio_notas(head));
                mostrar_aprobados(head, NOTA_APROBACION);
            }
            break;
        case 7:
            informar_resultado_archivo(
                guardar_base_binaria(head, ARCHIVO_BASE), ARCHIVO_BASE);
            break;
        case 8:
            informar_resultado_archivo(
                cargar_base_binaria(&head, ARCHIVO_BASE), ARCHIVO_BASE);
            break;
        case 9:
            informar_resultado_archivo(
                importar_desde_csv(&head, ARCHIVO_CSV), ARCHIVO_CSV);
            break;
        case 10:
            informar_resultado_archivo(exportar_a_csv(head, ARCHIVO_CSV), ARCHIVO_CSV);
            break;
        case 0:
            break;
        default:
            printf("Opción inexistente.\n");
            break;
        }
    } while (opcion != 0);

    liberar_lista(&head);
    printf("Programa finalizado.\n");

    return 0;
}

static int leer_entero(const char *mensaje, int *valor)
{
    char linea[128];
    char caracter_extra;

    printf("%s", mensaje);

    if (fgets(linea, sizeof linea, stdin) == NULL) {
        return 0;
    }

    return sscanf(linea, " %d %c", valor, &caracter_extra) == 1;
}

static int leer_nota(const char *mensaje, float *nota)
{
    char linea[128];
    char caracter_extra;

    printf("%s", mensaje);

    if (fgets(linea, sizeof linea, stdin) == NULL) {
        return 0;
    }

    return sscanf(linea, " %f %c", nota, &caracter_extra) == 1;
}

static int leer_nombre(char nombre[NOMBRE_MAX])
{
    printf("Nombre: ");

    if (fgets(nombre, NOMBRE_MAX, stdin) == NULL) {
        return 0;
    }

    nombre[strcspn(nombre, "\n")] = '\0';

    return nombre[0] != '\0' && strchr(nombre, ';') == NULL;
}

static void mostrar_menu(void)
{
    printf("\n--- Gestión de alumnos ---\n");
    printf("1. Dar de alta un alumno\n");
    printf("2. Listar alumnos\n");
    printf("3. Buscar alumno por ID\n");
    printf("4. Dar de baja un alumno\n");
    printf("5. Modificar nota de un alumno\n");
    printf("6. Mostrar promedio y aprobados\n");
    printf("7. Guardar base binaria\n");
    printf("8. Recuperar base binaria\n");
    printf("9. Importar desde CSV\n");
    printf("10. Exportar a CSV\n");
    printf("0. Salir\n");
}

static void informar_resultado_archivo(ResultadoArchivo resultado, const char *ruta)
{
    switch (resultado) {
    case ARCHIVO_OK:
        printf("Operación de archivo completada.\n");
        break;
    case ARCHIVO_ERROR_APERTURA:
        printf("No se pudo abrir %s.\n", ruta);
        break;
    case ARCHIVO_ERROR_ESCRITURA:
        printf("No se pudo escribir completamente el archivo.\n");
        break;
    case ARCHIVO_ERROR_FORMATO:
        printf("El archivo tiene un formato inválido.\n");
        break;
    case ARCHIVO_ERROR_MEMORIA:
        printf("No se pudo reservar memoria al cargar el archivo.\n");
        break;
    case ARCHIVO_ERROR_ID_DUPLICADO:
        printf("El archivo contiene IDs repetidos.\n");
        break;
    }
}
