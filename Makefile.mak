CC = gcc
CFLAGS = -Wall -Wextra -std=c11

all: main.exe

main.exe: main.o
	$(CC) main.o -o main.exe

main.o: main.c
	$(CC) $(CFLAGS) -c main.c

run: main.exe
	.\main.exe rejestr_szklarni.txt

clean:
	del /Q *.o main.exe

.PHONY: all run clean