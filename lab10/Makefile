CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2

ifeq ($(OS),Windows_NT)
    APP = wordle.exe
else
    APP = wordle
endif

.PHONY: all clean
all: $(APP)

$(APP): main.o dictionary.o game.o scores.o ui.o
	$(CC) $(CFLAGS) $^ -o $@

main.o: main.c dictionary.h game.h scores.h ui.h
	$(CC) $(CFLAGS) -c main.c -o main.o

dictionary.o: dictionary.c dictionary.h
	$(CC) $(CFLAGS) -c dictionary.c -o dictionary.o

game.o: game.c game.h dictionary.h
	$(CC) $(CFLAGS) -c game.c -o game.o

scores.o: scores.c scores.h dictionary.h
	$(CC) $(CFLAGS) -c scores.c -o scores.o

ui.o: ui.c ui.h game.h dictionary.h scores.h
	$(CC) $(CFLAGS) -c ui.c -o ui.o

clean:
	rm -f *.o wordle wordle.exe
