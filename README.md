# Guía: listas enlazadas simples en C (Linux)

Esta guía continúa los temas de **memoria dinámica** y **arrays dinámicos**.
La idea central es usar `malloc` para crear nodos que pueden estar en posiciones
distintas de memoria y conectarlos mediante punteros.

## Requisitos previos

- `struct` y `typedef`.
- Punteros y operadores `*`, `&` y `->`.
- Funciones.
- Memoria dinámica: `malloc`, `free` y comprobación de `NULL`.

## Cómo compilar los ejemplos

Desde el directorio `src/`:

```bash
cd src
make
./01_nodo_y_enlace
```

Las opciones de compilación nos ayudan a detectar errores temprano. Durante el
curso usaremos siempre esta base y, cuando corresponda, añadiremos herramientas
como Valgrind para verificar que no haya pérdidas de memoria.

## Índice de la guía

1. El dato, el nodo y el enlace.
2. Primera lista simple.
3. Crear y destruir nodos de forma segura.
4. Inserciones.
5. Búsquedas y consultas.
6. Eliminaciones.
7. Operaciones de práctica.
8. Listas con datos compuestos.
9. Extensiones.
10. Detalle de los ejemplos.
11. Proyecto integrador: gestión persistente de alumnos.
12. Autoevaluación y desafíos opcionales.

## Guía paso a paso según el índice

Esta es la ruta principal de lectura. Los archivos de `src/` son ejemplos
independientes y se consultan en el orden indicado en cada sección.

### 1. El dato, el nodo y el enlace

Un array reserva sus elementos en posiciones contiguas de memoria. Esto hace
que acceder por índice sea muy rápido, pero insertar o eliminar en el medio
obliga a desplazar elementos. Además, un array estático tiene una capacidad
fija; uno dinámico puede crecer con `realloc`, pero el bloque completo puede
tener que moverse.

Una lista enlazada reserva cada elemento por separado. Los nodos no necesitan
estar juntos en memoria: se conectan mediante direcciones.

```text
Array:  [Ana][Bruno][Carla]       posiciones contiguas

Lista:  [Ana | next] -> [Bruno | next] -> [Carla | NULL]
        nodos que pueden vivir en direcciones distintas
```

La separación entre el dato y el enlace es deliberada:

```c
typedef struct {
    int id;
    char nombre[NOMBRE_MAX];
} DATA;

typedef struct Nodo {
    DATA data;
    struct Nodo *next;
} NODO;
```

`DATA` modela la información de la aplicación; `NODO` aporta la estructura de
la lista. El primer ejemplo crea dos nodos manualmente, los enlaza y los libera:
`src/01_nodo_y_enlace.c`.

### 2. Primera lista simple

La lista se representa con un puntero al primer nodo:

```c
NODO *head = NULL;
```

Cuando `head` vale `NULL`, la lista está vacía. Para recorrerla sin perder el
inicio se usa un puntero auxiliar:

```c
const NODO *actual = head;

while (actual != NULL) {
    /* Usar actual->data. */
    actual = actual->next;
}
```

El recorrido de una lista simple es siempre **secuencial**: comienza en
`head`, avanza de nodo en nodo mediante `next` y termina cuando el siguiente
enlace es `NULL`.

```text
head -> [nodo 1] -> [nodo 2] -> [nodo 3] -> NULL
          actual      actual      actual
```

No existe acceso directo por posición como en un array. Para obtener el tercer
nodo, por ejemplo, primero hay que pasar por el primero y el segundo. Por eso
buscar, contar, imprimir o llegar al último nodo requieren recorrer la lista
desde `head` hacia adelante.

El ejemplo `src/02_insertar_e_imprimir.c` incorpora `head`, el recorrido y la
impresión de la lista completa.

### 3. Crear y destruir nodos de forma segura

La creación se concentra en una función. Si `malloc` falla, la función devuelve
`NULL`; quien la llama decide cómo informar el error y liberar lo que ya se
haya creado.

```c
NODO *nuevo = malloc(sizeof *nuevo);

if (nuevo == NULL) {
    return NULL;
}
```

Al terminar, cada nodo reservado debe liberarse una única vez. `liberar_lista`
recorre todos los enlaces y deja `head` en `NULL`. Estas funciones aparecen
desde `src/02_insertar_e_imprimir.c` y se reutilizan en los ejemplos siguientes.

Una **fuga de memoria** ocurre cuando el programa reserva memoria con `malloc`
pero termina sin llamar a `free` para liberarla. En una lista enlazada, cada
nodo creado debe liberarse; si se pierde su dirección o se olvida liberarlo, el
programa ya no puede recuperar esa memoria hasta que finaliza. En programas que
permanecen ejecutándose, esas fugas pueden acumularse.

En Linux, comprobá las fugas del ejemplo `src/02_insertar_e_imprimir.c` con
Valgrind:

```bash
valgrind --leak-check=full ./02_insertar_e_imprimir
```

#### Instalar Valgrind en Debian o Ubuntu

Desde una terminal, actualizá la información de los paquetes e instalalo:

```bash
sudo apt update
sudo apt install valgrind
```

Podés confirmar que quedó disponible con:

```bash
valgrind --version
```

Después compilá el ejemplo 02 y ejecutalo con Valgrind. Desde `src/`:

```bash
make 02_insertar_e_imprimir
valgrind --leak-check=full --show-leak-kinds=all ./02_insertar_e_imprimir
```

Al final del informe, el objetivo es que Valgrind indique que todos los bloques
del heap fueron liberados y que no hay errores de memoria.

### 4. Inserciones

La inserción depende de la posición, pero siempre conserva un principio: antes
de perder un enlace, se guarda la dirección que hace falta para conservar el
resto de la lista.

- Al inicio se actualiza la cabeza, por eso recibe `NODO **head`:

  ```c
  nuevo->next = *head;
  *head = nuevo;
  ```

  Ver `src/03_insertar_inicio.c`.

- Al final se recorre hasta el último nodo y se conecta `actual->next` con el
  nuevo nodo. Ver `src/02_insertar_e_imprimir.c`.

- Después de un ID se modifica el enlace del nodo de referencia; `head` no
  cambia. Ver `src/10_insertar_despues_de_id.c`.

- En una posición se trata especialmente el índice `0`, porque modifica
  `head`. Ver `src/11_insertar_en_posicion.c`.

### 5. Búsquedas y consultas

Estas operaciones recorren la lista, pero no cambian sus enlaces. Por eso sus
parámetros suelen ser `const NODO *head`.

- Buscar por ID devuelve un nodo o `NULL`: `src/04_buscar_por_id.c`.
- Contar nodos devuelve un `size_t`: `src/05_contar_nodos.c`.
- Obtener el mayor ID conserva un puntero al máximo encontrado:
  `src/12_maximo_por_id.c`.
- Sumar notas y filtrar aprobados muestran que `DATA` puede representar un
  alumno: `src/13_sumar_notas.c` y `src/14_mostrar_aprobados.c`.

### 6. Eliminaciones

Eliminar exige desenlazar el nodo antes de liberarlo. Nunca se debe llamar a
`free` y después intentar acceder a `next`: una vez liberado, ese nodo ya no se
puede usar.

Una función de eliminación debe cubrir estos casos:

| Caso | Qué debe ocurrir |
| --- | --- |
| Lista vacía | No hay nodo para liberar; la función informa que no pudo eliminar. |
| Primer nodo | `head` debe avanzar al segundo nodo antes de liberar el primero. |
| Nodo intermedio | El nodo anterior debe apuntar al siguiente del nodo eliminado. |
| Último nodo | El nodo anterior debe terminar apuntando a `NULL`. |
| Único nodo | Luego de eliminarlo, `head` debe quedar en `NULL`. |
| ID inexistente | La lista debe quedar exactamente igual y no se debe liberar nada. |

Para el caso del primer nodo, la secuencia es:

```c
NODO *eliminado = *head;
*head = eliminado->next;
free(eliminado);
```

Para eliminar por ID que no sea el primero se necesitan dos punteros:

- `anterior`: conserva el nodo que quedará antes del eliminado.
- `actual`: recorre el nodo que se está evaluando.

```c
anterior->next = actual->next;
free(actual);
```

Por ejemplo, al eliminar Bruno de esta lista:

```text
Ana -> Bruno -> Carla -> NULL
```

`anterior` apunta a Ana y `actual` a Bruno. Después de enlazar
`anterior->next` con `actual->next`, la lista queda así antes de liberar Bruno:

```text
Ana -> Carla -> NULL
```

Los casos de lista vacía y primer nodo se practican en
`src/06_eliminar_primero.c`; la eliminación por ID, incluidos nodo intermedio,
único nodo e ID inexistente, se practican en `src/07_eliminar_por_id.c`.

### 7. Operaciones de práctica

Estas operaciones consolidan el control de enlaces:

- Insertar ordenado: `src/08_insertar_ordenado.c`.
- Invertir toda la lista usando `anterior`, `actual` y `siguiente`:
  `src/09_invertir_lista.c`.

Los desafíos opcionales de ampliación se presentan al final de la
autoevaluación.

### 8. Listas con datos compuestos

El proyecto `src/15_gestion_alumnos/` aplica la lista a alumnos con `id`,
`nombre` y `nota`. Reúne alta, búsqueda, actualización, baja, promedio y
filtros. También separa el código en `main.c`, `lista_alumnos.h` y
`lista_alumnos.c`.

### 9. Extensiones

Las extensiones reutilizan el mismo concepto de nodo, pero cambian las reglas
de inserción, extracción o recorrido. No son estructuras totalmente nuevas:
son formas distintas de usar una lista enlazada.

| Estructura | Referencias principales | Regla | Uso típico |
| --- | --- | --- | --- |
| Pila | `top` | LIFO: el último que entra es el primero que sale. | Deshacer acciones, historial de llamadas, evaluación de expresiones. |
| Cola | `front` y `rear` | FIFO: el primero que entra es el primero que sale. | Turnos, tareas pendientes, mensajes o impresión. |
| Lista circular | `head` | El último nodo vuelve al primero. | Recorridos repetitivos, turnos rotativos o planificadores simples. |

#### Pila

Una pila usa el inicio de la lista como única zona de trabajo. `push` agrega un
nodo al comienzo y `pop` elimina el primer nodo; por eso ambas operaciones son
rápidas y no necesitan recorrer la lista.

```text
TOP -> [Entregar] -> [Resolver] -> [Leer] -> NULL
```

Ver `src/16_pila.c`.

#### Cola

Una cola necesita conocer sus dos extremos. `front` señala el próximo nodo que
sale y `rear` señala dónde entra el próximo dato. Al quitar el último nodo, es
fundamental dejar ambos punteros en `NULL`.

```text
FRONT -> [Leer] -> [Resolver] -> [Entregar] -> NULL <- REAR
```

Ver `src/17_cola.c`.

#### Lista circular

En una lista circular no existe un enlace final con `NULL`: el último nodo
apunta otra vez a `head`. Por eso el recorrido debe detenerse al volver al
inicio, no al encontrar `NULL`.

```text
HEAD -> [Ana] -> [Bruno] -> [Carla]
  ^                               |
  +-------------------------------+
```

Antes de liberar sus nodos, se debe romper el círculo y convertirla
temporalmente en una lista simple. Ver `src/18_lista_circular.c`.

## Detalle de los ejemplos

### Ejemplo 01: el enlace entre nodos

Trabajaremos primero el archivo `src/01_nodo_y_enlace.c`. Antes de continuar,
deberías poder explicar qué representa cada flecha en este esquema:

```text
head
  |
  v
+---------+------+    +---------+------+
| valor 5 | next | -> | valor 8 | NULL |
+---------+------+    +---------+------+
```

Un nodo no guarda al siguiente nodo completo: guarda su **dirección de memoria**.

#### `DATA` y `NODO`: responsabilidades separadas

Usaremos dos estructuras desde el inicio:

```c
typedef struct {
    int id;
    char nombre[50];
} DATA;

typedef struct Nodo {
    DATA data;
    struct Nodo *next;
} NODO;
```

Así la lista se ocupa de enlazar nodos y `DATA` describe la información de la
aplicación. Más adelante podremos reemplazar `DATA` por `Alumno`, `Producto` o
`Paciente` sin cambiar la lógica de enlaces. Una lista basada en `void *` sería
todavía más genérica, pero requiere definir quién copia y libera cada dato; la
veremos luego de dominar esta versión segura y clara.

#### Variación para practicar

Modificá el primer ejemplo para que haya tres nodos con los valores `5`, `8` y
`13`. En vez de imprimir cada nodo por separado, recorré la lista desde `head`
con un `while` e imprimí un valor por línea. No olvides liberar los tres nodos.

### Ejemplo 02: insertar e imprimir

El archivo `src/02_insertar_e_imprimir.c` lleva el ejemplo anterior a
funciones reutilizables:

- `crear_nodo(DATA data)`: reserva memoria y carga un dato en un nodo.
- `insertar_final(NODO **head, DATA data)`: crea un nodo y lo añade al final.
- `imprimir_lista(const NODO *head)`: recorre toda la lista sin modificarla.
- `liberar_lista(NODO **head)`: libera todos los nodos y deja `head` en `NULL`.

La función de inserción recibe `NODO **head` porque, al insertar el primer
nodo, necesita modificar el puntero `head` del programa principal. En cambio,
la función de impresión recibe `const NODO *head`: solo lee la lista.

Tanto este ejemplo como el tercero usan `crear_nodo`. La diferencia queda
concentrada en el enlace: `insertar_final` busca el último nodo antes de
conectar `nuevo`, mientras que `insertar_inicio` conecta `nuevo` directamente
con el antiguo `head`.

Para ejecutarlo:

```bash
cd src
make 02_insertar_e_imprimir
./02_insertar_e_imprimir
```

### Ejemplo 03: insertar al inicio

El archivo `src/03_insertar_inicio.c` separa la creación de un nodo de su
inserción en la lista:

- `crear_nodo(DATA data)` reserva memoria y carga el dato.
- `insertar_inicio(NODO **head, DATA data)` enlaza el nodo nuevo al comienzo.

La operación esencial es:

```c
nuevo->next = *head;
*head = nuevo;
```

Por eso, aunque los datos se agregan en el orden Ana, Bruno y Carla, la lista
se imprime en el orden Carla, Bruno y Ana. El programa la muestra después de
cada inserción para hacer visible ese cambio.

```bash
cd src
make 03_insertar_inicio
./03_insertar_inicio
```

### Ejemplo 04: buscar por identificador

El archivo `src/04_buscar_por_id.c` incorpora una operación de consulta:

```c
const NODO *buscar_por_id(const NODO *head, int id);
```

La función recorre la lista con `actual`. Si encuentra un nodo cuyo `id`
coincide, devuelve su dirección; si llega a `NULL`, el dato no existe y
devuelve `NULL`. El programa prueba ambos casos: busca el identificador `2`
(que corresponde a Bruno) y el `99` (que no existe).

El resultado de la búsqueda es `const NODO *` porque la función y quien llama
solo necesitan consultar el dato, no modificarlo.

```bash
cd src
make 04_buscar_por_id
./04_buscar_por_id
```

### Ejemplo 05: contar nodos

El archivo `src/05_contar_nodos.c` agrega una consulta que devuelve la cantidad
de nodos de la lista:

```c
size_t contar_nodos(const NODO *head);
```

La función empieza con un contador en cero y lo incrementa una vez por cada
nodo recorrido. El ejemplo prueba primero una lista vacía (resultado `0`) y
después una lista de tres elementos (resultado `3`). Se usa `size_t` porque
representa cantidades y se imprime con `%zu`.

```bash
cd src
make 05_contar_nodos
./05_contar_nodos
```

### Ejemplo 06: eliminar el primer nodo

El archivo `src/06_eliminar_primero.c` presenta la primera operación que quita
un nodo de la lista:

```c
int eliminar_primero(NODO **head);
```

Cuando la lista no está vacía, guarda el nodo que se va a eliminar, mueve
`head` al segundo nodo y recién entonces libera el nodo anterior:

```c
NODO *eliminado = *head;
*head = eliminado->next;
free(eliminado);
```

Si `*head` es `NULL`, la función devuelve `0` y no intenta liberar nada. El
programa elimina los tres nodos uno por uno y finalmente demuestra el caso de
lista vacía. `liberar_lista` reutiliza `eliminar_primero`, evitando repetir la
lógica de liberación.

```bash
cd src
make 06_eliminar_primero
./06_eliminar_primero
```

### Ejemplo 07: eliminar por identificador

El archivo `src/07_eliminar_por_id.c` elimina un nodo indicado por su `id`:

```c
int eliminar_por_id(NODO **head, int id);
```

Si el ID corresponde al primer nodo, reutiliza `eliminar_primero`. Para los
demás casos, recorre la lista manteniendo dos punteros:

- `anterior`: el nodo que queda antes del que se está revisando.
- `actual`: el nodo candidato a eliminar.

Al encontrar el ID, el enlace que saltea el nodo es:

```c
anterior->next = actual->next;
free(actual);
```

El programa demuestra la eliminación de un nodo intermedio, el primero, un ID
inexistente y el último nodo.

```bash
cd src
make 07_eliminar_por_id
./07_eliminar_por_id
```

### Ejemplo 08: insertar ordenado por ID

El archivo `src/08_insertar_ordenado.c` mantiene la lista ordenada de menor a
mayor identificador, aunque los datos se carguen en otro orden. La función es:

```c
int insertar_ordenado(NODO **head, DATA data);
```

Hay dos situaciones:

- Si la lista está vacía o el nuevo ID es menor que el primero, el nodo se
  inserta al inicio.
- En otro caso, se recorre con `anterior` y `actual` hasta encontrar la
  posición. Entonces se realizan los dos enlaces:

```c
nuevo->next = actual;
anterior->next = nuevo;
```

Los datos de prueba se agregan en este orden: Carla (`3`), Ana (`1`), Bruno
(`2`) y Diego (`4`). Tras cada inserción, la lista se conserva ordenada. Si
hay IDs iguales, este ejemplo inserta el nuevo nodo después de los existentes
con ese mismo ID.

```bash
cd src
make 08_insertar_ordenado
./08_insertar_ordenado
```

### Ejemplo 09: invertir la lista

El archivo `src/09_invertir_lista.c` invierte el orden de una lista sin crear
ni liberar nodos durante la operación:

```c
void invertir_lista(NODO **head);
```

Utiliza tres punteros de trabajo:

- `anterior`: el fragmento que ya quedó invertido.
- `actual`: el nodo cuyo enlace se invierte en esta vuelta.
- `siguiente`: guarda el resto de la lista antes de cambiar `actual->next`.

El orden de estas instrucciones es importante:

```c
siguiente = actual->next;
actual->next = anterior;
anterior = actual;
actual = siguiente;
```

Al terminar el recorrido, `anterior` apunta al antiguo último nodo, por eso se
asigna a `head`. El ejemplo transforma Ana → Bruno → Carla en Carla → Bruno →
Ana.

```bash
cd src
make 09_invertir_lista
./09_invertir_lista
```

### Ejemplo 10: insertar después de un ID

El archivo `src/10_insertar_despues_de_id.c` combina búsqueda e inserción:

```c
int insertar_despues_de_id(NODO *head, int id_referencia, DATA data);
```

Primero busca el nodo de referencia. Si existe, el nuevo nodo se inserta entre
la referencia y el que antes era su siguiente nodo:

```c
nuevo->next = referencia->next;
referencia->next = nuevo;
```

Esta operación recibe `NODO *head` y no `NODO **head`, porque no inserta al
inicio ni reemplaza la cabeza de la lista. El ejemplo inserta a Diego después
de Bruno (ID `2`) y luego demuestra que no inserta nada si el ID `99` no
existe.

```bash
cd src
make 10_insertar_despues_de_id
./10_insertar_despues_de_id
```

### Ejemplo 11: insertar en una posición

El archivo `src/11_insertar_en_posicion.c` agrega una inserción por índice:

```c
int insertar_en_posicion(NODO **head, DATA data, size_t posicion);
```

Las posiciones válidas van desde `0` hasta la cantidad actual de nodos. Por
ejemplo, en una lista de tres nodos, la posición `3` agrega el dato al final.

- La posición `0` cambia `head` e inserta antes del primer nodo.
- Las demás posiciones encuentran el nodo `anterior` y realizan los enlaces:

```c
nuevo->next = anterior->next;
anterior->next = nuevo;
```

El ejemplo inserta Ana al inicio, Carla al final y Bruno entre ambos. Después
intenta una posición inválida para mostrar que la lista permanece sin cambios.

```bash
cd src
make 11_insertar_en_posicion
./11_insertar_en_posicion
```

### Ejemplo 12: máximo por ID

El archivo `src/12_maximo_por_id.c` encuentra el nodo cuyo identificador es
mayor:

```c
const NODO *maximo_por_id(const NODO *head);
```

Una lista vacía no tiene máximo, por lo que devuelve `NULL`. Si hay nodos, el
primer nodo se toma inicialmente como máximo y cada nodo siguiente lo reemplaza
solo si su ID es mayor:

```c
if (actual->data.id > maximo->data.id) {
    maximo = actual;
}
```

El ejemplo primero consulta una lista vacía y luego encuentra a Diego (ID `4`)
en una lista cargada en orden no ordenado.

```bash
cd src
make 12_maximo_por_id
./12_maximo_por_id
```

### Ejemplo 13: sumar notas

El archivo `src/13_sumar_notas.c` cambia `DATA` para representar un alumno:

```c
typedef struct {
    int id;
    char nombre[NOMBRE_MAX];
    float nota;
} DATA;
```

Esto confirma la separación entre `DATA` y `NODO`: las funciones que crean,
enlazan y liberan nodos se mantienen iguales; solamente la consulta nueva sabe
que existe el campo `nota`.

```c
float sumar_notas(const NODO *head);
```

La función comienza la suma en `0.0f` y agrega la nota de cada nodo. Con las
notas 8.5, 6.0 y 9.0, el resultado es 23.50.

```bash
cd src
make 13_sumar_notas
./13_sumar_notas
```

### Ejemplo 14: filtrar alumnos aprobados

El archivo `src/14_mostrar_aprobados.c` recorre una lista de alumnos y muestra
solamente los nodos que cumplen una condición:

```c
void mostrar_aprobados(const NODO *head, float nota_minima);
```

La función no crea, elimina ni cambia enlaces. Solo consulta cada `nota` y la
compara con el mínimo recibido:

```c
if (actual->data.nota >= nota_minima) {
    /* Mostrar al alumno. */
}
```

El ejemplo define `NOTA_APROBACION` como `6.0f`. Ana y Carla se muestran como
aprobados, Bruno y Diego no. También contempla el caso en que ningún nodo
cumple el filtro.

```bash
cd src
make 14_mostrar_aprobados
./14_mostrar_aprobados
```

### Ejemplo 15: gestión de alumnos

El archivo `src/15_gestion_alumnos.c` integra las operaciones aprendidas en
una lista de alumnos. Su programa principal demuestra:

1. Dar de alta a Ana, Bruno y Carla.
2. Consultar al alumno con ID `2`.
3. Calcular el promedio de notas y mostrar aprobados.
4. Dar de baja al alumno con ID `2`.
5. Imprimir el estado final y liberar toda la memoria.

Las funciones usan nombres del dominio para hacer visible la aplicación de la
lista:

```c
int alta_alumno(NODO **head, DATA alumno);
int baja_alumno(NODO **head, int id);
float promedio_notas(const NODO *head);
```

`alta_alumno` evita IDs duplicados antes de crear un nodo. El ejercicio deja
pendiente un desafío útil: distinguir con mayor precisión entre un ID repetido
y un error al reservar memoria, en lugar de que ambos devuelvan `0`.

```bash
cd src
make 15_gestion_alumnos
./15_gestion_alumnos
```

### Ejemplo 16: pila

El archivo `src/16_pila.c` implementa una pila mediante una lista simple. El
puntero `top` representa el nodo que está arriba de la pila.

```c
int push(NODO **top, DATA data);
int pop(NODO **top, DATA *dato_extraido);
```

`push` es la misma idea que insertar al inicio: el nodo nuevo pasa a apuntar al
antiguo `top`. `pop` guarda el dato opcionalmente, avanza `top` al siguiente
nodo y libera el nodo extraído. Por eso la pila sigue el orden LIFO: el último
dato insertado es el primero que se extrae.

El parámetro `dato_extraido` permite devolver el `DATA` que salió de la pila.
Para liberar una pila sin necesitar sus datos, `liberar_pila` llama a
`pop(top, NULL)` repetidamente.

```bash
cd src
make 16_pila
./16_pila
```

### Ejemplo 17: cola

El archivo `src/17_cola.c` implementa una cola mediante una lista simple. La
cola conserva dos punteros:

- `front`: el primer nodo, que será el próximo en salir.
- `rear`: el último nodo, donde se agrega el próximo dato.

```c
int enqueue(NODO **front, NODO **rear, DATA data);
int dequeue(NODO **front, NODO **rear, DATA *dato_extraido);
```

`enqueue` conecta el nuevo nodo a `rear` y actualiza ese extremo. `dequeue`
extrae desde `front`. Cuando se extrae el último nodo, ambos punteros deben
volver a `NULL`; de lo contrario, `rear` quedaría apuntando a memoria liberada.

La cola sigue el orden FIFO: con Leer, Resolver y Entregar, los `dequeue`
devuelven Leer, luego Resolver y por último Entregar.

```bash
cd src
make 17_cola
./17_cola
```

### Ejemplo 18: lista circular

El archivo `src/18_lista_circular.c` usa el mismo tipo de nodo de una lista
simple, pero cambia una regla esencial: el último nodo no apunta a `NULL`, sino
que vuelve a `head`.

```text
HEAD -> Ana -> Bruno -> Carla
  ^                         |
  +-------------------------+
```

Por esa razón, el recorrido no puede ser `while (actual != NULL)`. Se inicia
en `head`, se procesa al menos un nodo y termina al volver a `head`:

```c
do {
    /* Procesar actual. */
    actual = actual->next;
} while (actual != head);
```

El primer nodo de una lista circular apunta a sí mismo. Al liberar la lista,
primero se encuentra el último nodo y se cambia su enlace a `NULL`; recién
entonces se libera como una lista simple. Esto evita un recorrido infinito.

```bash
cd src
make 18_lista_circular
./18_lista_circular
```

## Proyecto integrador: gestión persistente de alumnos

El proyecto integrador se encuentra en `src/19_gestion_alumnos/` y contiene un
programa modular e interactivo:

```text
19_gestion_alumnos/
├── main.c              # Menú e interacción con la persona usuaria
├── lista_alumnos.h     # Tipos, resultados y prototipos públicos
├── lista_alumnos.c     # Lista enlazada, base binaria e intercambio CSV
├── Makefile
└── data/
    ├── alumnos.dat     # Base binaria creada por el programa
    └── alumnos.csv     # Archivo de ejemplo para importar o exportar
```

El menú permite dar de alta, listar, buscar, dar de baja y modificar la nota de
alumnos; también permite consultar el promedio y los aprobados, guardar los
datos en la base binaria `data/alumnos.dat`, importar desde CSV y exportar a
CSV.

La base binaria guarda un `DATA` por alumno con `fwrite` y lo recupera con
`fread`. No se guarda `NODO`, porque su campo `next` es un puntero válido solo
mientras el programa se está ejecutando.

El CSV se usa únicamente como formato de intercambio. Su formato es:

```text
id;nombre;nota
1;Ana;8.50
```

Al recuperar la base binaria o importar un CSV, el programa carga primero una
lista temporal. Solo si todo el archivo es válido libera la lista actual y la
reemplaza; de ese modo, un error de formato, un ID repetido o una falta de
memoria no destruye los datos que ya estaban cargados.

La operación `actualizar_nota` completa el CRUD del proyecto: recibe
`NODO *head` porque modifica el dato de un nodo existente, pero no cambia los
enlaces ni el comienzo de la lista.

```bash
cd src/19_gestion_alumnos
make
./gestion_alumnos
```

## Autoevaluación

Usá esta sección al terminar la guía. La idea no es memorizar código, sino
poder explicar qué ocurre con los punteros, los enlaces y la memoria en cada
operación.

### Conceptos

Respondé sin consultar los ejemplos:

1. ¿Qué responsabilidad tiene `DATA` y cuál tiene `NODO`?
2. ¿Qué representa `head == NULL` en una lista simple?
3. ¿Por qué `insertar_inicio` recibe `NODO **head`, mientras que
   `buscar_por_id` recibe `const NODO *head`?
4. Al eliminar el primer nodo, ¿por qué se avanza `head` antes de llamar a
   `free`?
5. ¿Para qué se usan `anterior`, `actual` y `siguiente` al invertir una lista?
6. ¿Qué diferencia de comportamiento hay entre una pila y una cola?
7. ¿Por qué una lista circular no se puede recorrer con
   `while (actual != NULL)`?
8. ¿Por qué la base binaria guarda `DATA` y no la estructura completa `NODO`?

### Casos que deberías poder resolver

Sin mirar la implementación, indicá qué debe hacer una función ante cada caso:

| Operación | Caso | Resultado esperado |
| --- | --- | --- |
| `insertar_inicio` | Lista vacía | El nodo nuevo pasa a ser `head`. |
| `insertar_final` | Lista vacía | El nodo nuevo es primero y último. |
| `buscar_por_id` | ID inexistente | Devuelve `NULL`. |
| `eliminar_primero` | Lista vacía | No libera memoria y señala que no pudo eliminar. |
| `eliminar_por_id` | Único nodo | Actualiza `head` a `NULL` y libera el nodo. |
| `insertar_en_posicion` | Posición igual a la cantidad de nodos | Inserta al final. |
| `pop` | Pila vacía | No extrae ningún dato. |
| `dequeue` | Último nodo de la cola | Deja `front` y `rear` en `NULL`. |
| `cargar_base_binaria` | Archivo inválido | Conserva la lista que ya estaba cargada. |

### Desafío final

Agregá al proyecto `19_gestion_alumnos` una opción de menú que permita mostrar
solo los alumnos desaprobados. Como condición, la nota debe ser menor que
`NOTA_APROBACION`.

La solución debería:

1. Declarar el prototipo en `lista_alumnos.h`.
2. Implementar el recorrido en `lista_alumnos.c` sin crear ni liberar nodos.
3. Incorporar una nueva opción en el menú de `main.c`.
4. Probar una lista con alumnos aprobados, desaprobados y una lista vacía.

### Desafíos opcionales de ampliación

Estos ejercicios reutilizan las operaciones de la guía y sirven para practicar
antes de pasar a otra estructura de datos.

1. **Eliminar IDs repetidos**

   Partiendo de una lista que puede tener IDs duplicados, conservá la primera
   aparición de cada ID y eliminá las demás. Cada nodo eliminado debe
   desenlazarse y liberarse con `free`.

2. **Copiar una lista**

   Implementá una función que reciba una lista original y cree una segunda
   lista con los mismos `DATA`. La copia debe tener nodos propios: al modificar
   o liberar una lista, la otra debe continuar siendo válida.

3. **Concatenar dos listas**

   Uní la lista B al final de la lista A. Definí claramente qué sucede con B:
   una solución segura puede transferir sus nodos y dejar su `head` en `NULL`.
   No se deben copiar punteros que hagan que ambas listas compartan nodos sin
   haberlo previsto.

4. **Separar una lista según una condición**

   A partir de una lista de alumnos, construí dos listas: aprobados y
   desaprobados. Podés crear nodos nuevos para cada resultado o mover los nodos
   existentes, pero debés documentar cuál de las dos estrategias elegiste y
   liberar toda la memoria al finalizar.

Para cualquiera de estos desafíos, probá como mínimo una lista vacía, una lista
de un solo nodo y una lista de varios nodos. En Linux, verificá el resultado
con Valgrind.

### Criterio de cierre

La guía está aprobada si podés crear, recorrer, insertar, buscar, eliminar y
liberar una lista simple sin fugas de memoria; explicar cuándo una función
necesita `NODO **`; y ejecutar el proyecto integrador guardando la base binaria
e importando o exportando el CSV.
