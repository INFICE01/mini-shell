CC=gcc
CFLAGS=-Wall -I.
SRC=main.c src/parser.c src/executor.c src/builtins.c
OUT=shell

all:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

clean:
	rm -f $(OUT)
