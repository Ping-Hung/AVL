CC=gcc
FLAGS=-Werror -Wall -pedantic -std=c99
SRC=$(wildcard src/*.c)
EXE=pa4

$(EXE): $(EXE).c $(SRC)
	$(CC) $(EXE).c $(SRC) $(FLAGS) -o $(EXE)

clean:
	rm $(EXE)


