CC := gcc
CFLAGS := -Wall -Wextra -Werror -std=c11

PROGRAMAS := 01_nodo_y_enlace 02_insertar_e_imprimir 03_insertar_inicio 04_buscar_por_id 05_contar_nodos 06_eliminar_primero 07_eliminar_por_id 08_insertar_ordenado 09_invertir_lista 10_insertar_despues_de_id 11_insertar_en_posicion 12_maximo_por_id 13_sumar_notas 14_mostrar_aprobados 15_gestion_alumnos 16_pila 17_cola 18_lista_circular

all: $(PROGRAMAS)

01_nodo_y_enlace: 01_nodo_y_enlace.c
	$(CC) $(CFLAGS) $< -o $@

02_insertar_e_imprimir: 02_insertar_e_imprimir.c
	$(CC) $(CFLAGS) $< -o $@

03_insertar_inicio: 03_insertar_inicio.c
	$(CC) $(CFLAGS) $< -o $@

04_buscar_por_id: 04_buscar_por_id.c
	$(CC) $(CFLAGS) $< -o $@

05_contar_nodos: 05_contar_nodos.c
	$(CC) $(CFLAGS) $< -o $@

06_eliminar_primero: 06_eliminar_primero.c
	$(CC) $(CFLAGS) $< -o $@

07_eliminar_por_id: 07_eliminar_por_id.c
	$(CC) $(CFLAGS) $< -o $@

08_insertar_ordenado: 08_insertar_ordenado.c
	$(CC) $(CFLAGS) $< -o $@

09_invertir_lista: 09_invertir_lista.c
	$(CC) $(CFLAGS) $< -o $@

10_insertar_despues_de_id: 10_insertar_despues_de_id.c
	$(CC) $(CFLAGS) $< -o $@

11_insertar_en_posicion: 11_insertar_en_posicion.c
	$(CC) $(CFLAGS) $< -o $@

12_maximo_por_id: 12_maximo_por_id.c
	$(CC) $(CFLAGS) $< -o $@

13_sumar_notas: 13_sumar_notas.c
	$(CC) $(CFLAGS) $< -o $@

14_mostrar_aprobados: 14_mostrar_aprobados.c
	$(CC) $(CFLAGS) $< -o $@

15_gestion_alumnos: 15_gestion_alumnos.c
	$(CC) $(CFLAGS) $< -o $@

16_pila: 16_pila.c
	$(CC) $(CFLAGS) $< -o $@

17_cola: 17_cola.c
	$(CC) $(CFLAGS) $< -o $@

18_lista_circular: 18_lista_circular.c
	$(CC) $(CFLAGS) $< -o $@

19_gestion_alumnos:
	$(MAKE) -C 19_gestion_alumnos

clean:
	rm -f $(PROGRAMAS)

.PHONY: all clean 19_gestion_alumnos
