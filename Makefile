CC=gcc
FLAGS=-Werror -Wall -Wvla -pedantic -std=c99 -g
SRC=$(wildcard src/*.c)
EXE=pa4

$(EXE): $(EXE).c $(SRC)
	$(CC) $(EXE).c $(SRC) $(FLAGS) -o $(EXE)

generate_examples: write_example.c
	$(CC) write_example.c $(FLAGS) -o write_example

clean:
	rm $(EXE)

.PHONY: clean
