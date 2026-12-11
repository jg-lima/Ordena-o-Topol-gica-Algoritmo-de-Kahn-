CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
OBJ = main.o grafo.o

kahn: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

main.o: main.c grafo.h
grafo.o: grafo.c grafo.h

clean:
	rm -f $(OBJ) kahn

.PHONY: clean
