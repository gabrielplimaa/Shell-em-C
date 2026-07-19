CC = gcc
CFLAGS = -g -Wall

objects = main.o

shell: $(objects)
	$(CC) $(CFLAGS) -o shell $(objects)

main.o: main.c

.PHONY: clean
clean:
	rm -f $(objects) shell