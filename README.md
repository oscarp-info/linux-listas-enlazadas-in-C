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

1. **El dato, el nodo y el enlace**
   - Limitaciones de un array para inserciones y borrados.
   - `DATA`: el dato que queremos almacenar.
   - Estructura autoreferenciada `NODO`: un `DATA` + puntero al siguiente nodo.
   - Crear, enlazar y liberar manualmente dos nodos, paso por paso.
   - Ejemplo: `01_nodo_y_enlace.c`.

2. **Primera lista simple**
   - El puntero `head` (cabeza de la lista).
   - Lista vacía: `head == NULL`.
   - Recorrido con un puntero auxiliar.
   - Ejemplo: `02_insertar_e_imprimir.c`.

3. **Crear y destruir nodos de forma segura**
   - Función `crear_nodo` y validación de `malloc`.
   - Función `liberar_lista`.
   - Verificación con Valgrind como práctica recomendada en Linux.
   - Ejemplos: desde `02_insertar_e_imprimir.c`.

4. **Inserciones**
   - Insertar al inicio.
   - Insertar al final.
   - Insertar después de un valor o en una posición dada.
   - Cuándo una función recibe `NODO *` y cuándo `NODO **`.
   - Ejemplos: `03_insertar_inicio.c`, `02_insertar_e_imprimir.c`,
     `10_insertar_despues_de_id.c` y `11_insertar_en_posicion.c`.

5. **Búsquedas y consultas**
   - Buscar un valor.
   - Contar nodos.
   - Sumar, calcular máximo y filtrar datos.
   - Ejemplos: `04_buscar_por_id.c`, `05_contar_nodos.c`,
     `12_maximo_por_id.c`, `13_sumar_notas.c` y `14_mostrar_aprobados.c`.

6. **Eliminaciones**
   - Eliminar el primero.
   - Eliminar por identificador.
   - Casos límite: lista vacía, único nodo y nodo inexistente.
   - Ejemplos: `06_eliminar_primero.c` y `07_eliminar_por_id.c`.

7. **Operaciones de práctica**
   - Invertir la lista.
   - Insertar ordenado.
   - Desafíos opcionales: eliminar repetidos; copiar, concatenar o separar una
     lista.
   - Ejemplos: `08_insertar_ordenado.c` y `09_invertir_lista.c`.

8. **Listas con datos compuestos**
   - Un nodo que contiene una estructura `Alumno`, `Producto` o `Paciente`.
   - Alta, búsqueda y baja por identificador.
   - Ejemplos: `13_sumar_notas.c`, `14_mostrar_aprobados.c` y
     `15_gestion_alumnos.c`.

9. **Extensiones**
   - Pila y cola con listas simples.
   - Listas circulares (opcional).
   - Ejemplos: `16_pila.c`, `17_cola.c` y `18_lista_circular.c`.

## Ruta de ejercicios incrementales

Los números de archivo reflejan el orden en que fueron creados. La siguiente
tabla indica el **orden conceptual recomendado de lectura y práctica**, que
agrupa esos ejemplos según el índice anterior.

| Bloque | Paso | Ejercicio |
| --- | --- | --- |
| 1 | Comprender el enlace | `01_nodo_y_enlace.c`: crear y enlazar manualmente dos nodos. |
| 2 y 3 | Crear, destruir y recorrer | `02_insertar_e_imprimir.c`: `crear_nodo`, `insertar_final`, impresión y liberación. |
| 4 | Insertar al inicio | `03_insertar_inicio.c`: modificar `head` con `NODO **head`. |
| 4 | Insertar después de un ID | `10_insertar_despues_de_id.c`: buscar una referencia y enlazar después. |
| 4 | Insertar por posición | `11_insertar_en_posicion.c`: insertar al inicio, en el medio o al final. |
| 5 | Buscar por ID | `04_buscar_por_id.c`: tratar el resultado `NULL`. |
| 5 | Contar nodos | `05_contar_nodos.c`: consultar una lista vacía y una lista con datos. |
| 5 | Obtener el máximo | `12_maximo_por_id.c`: identificar el nodo con mayor ID. |
| 5 | Sumar y filtrar | `13_sumar_notas.c` y `14_mostrar_aprobados.c`: consultas sobre notas. |
| 6 | Borrar el inicio | `06_eliminar_primero.c`: avanzar `head` y liberar el nodo eliminado. |
| 6 | Borrar por ID | `07_eliminar_por_id.c`: usar `anterior` y `actual`. |
| 7 | Insertar ordenado | `08_insertar_ordenado.c`: mantener el orden según el ID. |
| 7 | Invertir la lista | `09_invertir_lista.c`: reenlazar con `anterior`, `actual` y `siguiente`. |
| 8 | Integrar alumnos | `15_gestion_alumnos.c`: alta, consulta, baja y consultas de notas. |
| 9 | Pila | `16_pila.c`: implementar `push` y `pop` con una lista simple. |
| 9 | Cola | `17_cola.c`: implementar `enqueue` y `dequeue` con `front` y `rear`. |
| 9 | Lista circular | `18_lista_circular.c`: recorrer y liberar una lista cuyo último nodo apunta al primero. |
| Proyecto | Gestión persistente | `19_gestion_alumnos/`: menú modular con guardado y recuperación CSV. |

## Primer concepto: el enlace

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

### `DATA` y `NODO`: responsabilidades separadas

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

## Variación para practicar

Modificá el primer ejemplo para que haya tres nodos con los valores `5`, `8` y
`13`. En vez de imprimir cada nodo por separado, recorré la lista desde `head`
con un `while` e imprimí un valor por línea. No olvides liberar los tres nodos.

## Segundo ejemplo: insertar e imprimir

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

## Tercer ejemplo: insertar al inicio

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

## Cuarto ejemplo: buscar por identificador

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

## Quinto ejemplo: contar nodos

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

## Sexto ejemplo: eliminar el primer nodo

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

## Séptimo ejemplo: eliminar por identificador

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

## Octavo ejemplo: insertar ordenado por ID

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

## Noveno ejemplo: invertir la lista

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

## Décimo ejemplo: insertar después de un ID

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

## Undécimo ejemplo: insertar en una posición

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

## Duodécimo ejemplo: máximo por ID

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

## Decimotercer ejemplo: sumar notas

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

## Decimocuarto ejemplo: filtrar alumnos aprobados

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

## Decimoquinto ejemplo: gestión de alumnos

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

## Decimosexto ejemplo: pila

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

## Decimoséptimo ejemplo: cola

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

## Decimoctavo ejemplo: lista circular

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

El directorio `src/19_gestion_alumnos/` conserva los ejemplos anteriores sin
modificarlos y contiene un programa modular e interactivo:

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

### Criterio de cierre

La guía está aprobada si podés crear, recorrer, insertar, buscar, eliminar y
liberar una lista simple sin fugas de memoria; explicar cuándo una función
necesita `NODO **`; y ejecutar el proyecto integrador guardando la base binaria
e importando o exportando el CSV.
