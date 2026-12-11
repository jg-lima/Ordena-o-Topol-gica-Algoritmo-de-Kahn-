CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
OBJ = main.o grafo.o fila.o

kahn: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

main.o: main.c grafo.h
grafo.o: grafo.c grafo.h
fila.o: fila.c fila.h

clean:
	rm -f $(OBJ) kahn

.PHONY: clean
