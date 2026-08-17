CC := gcc
CFLAGS := -Wall -Wextra -Werror -std=c11
OBJETOS := main.o lista_alumnos.o
PROGRAMA := gestion_alumnos

$(PROGRAMA): $(OBJETOS)
	$(CC) $(CFLAGS) $(OBJETOS) -o $@

main.o: main.c lista_alumnos.h
	$(CC) $(CFLAGS) -c main.c -o $@

lista_alumnos.o: lista_alumnos.c lista_alumnos.h
	$(CC) $(CFLAGS) -c lista_alumnos.c -o $@

clean:
	rm -f $(OBJETOS) $(PROGRAMA)

.PHONY: clean
