exec = test.out
sources = $(wildcard src/*.c)
flags = -g3 -std=c23 -Wall -Wextra -lSDL3
cc = gcc

make:
	$(cc) $(sources) $(flags) -o $(exec)

clean:
	rm *.out
