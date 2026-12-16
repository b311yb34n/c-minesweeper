# -*- Makefile -*-

FLAGS = -lncurses
CC = gcc

all: minesweeper

minesweeper: main.o ui.o board.o 
	$(CC) main.o ui.o board.o $(FLAGS) -o minesweeper

main.o: main.c minesweeper.h
	$(CC) -c main.c minesweeper.h

ui.o: ui.c minesweeper.h
	$(CC) -c ui.c minesweeper.h

board.o: board.c minesweeper.h
	$(CC) -c board.c minesweeper.h

clean:
	rm *.o minesweeper

