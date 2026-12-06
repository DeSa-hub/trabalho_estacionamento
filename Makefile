CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c11
LDFLAGS = -lm

TARGET = estacionamento
OBJS = main.o avl.o fila.o hash.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(LDFLAGS)

main.o: main.c avl.h fila.h hash.h
	$(CC) $(CFLAGS) -c main.c

avl.o: avl.c avl.h
	$(CC) $(CFLAGS) -c avl.c

fila.o: fila.c fila.h
	$(CC) $(CFLAGS) -c fila.c

hash.o: hash.c hash.h
	$(CC) $(CFLAGS) -c hash.c

run: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)