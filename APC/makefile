CC = gcc
CFLAGS = -Wall

OBJ := $(patsubst %.c, %.o, $(wildcard *.c))

apc: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f *.o apc