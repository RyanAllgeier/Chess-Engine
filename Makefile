CC = gcc
CFLAGS =  -Wall -Wextra -O2

chess: main.o movegen.o board.o uci.o
	$(CC) $(CFLAGS) main.o movegen.o board.o uci.o -o chess

main.o: main.c movegen.h board.h uci.h
	$(CC) $(CFLAGS) -c main.c

movegen.o: movegen.c movegen.h board.h
	$(CC) $(CFLAGS) -c movegen.c

board.o: board.c board.h
	$(CC) $(CFLAGS) -c board.c

uci.o: uci.c uci.h
	$(CC) $(CFLAGS) -c uci.c

.PHONY: clean
clean:
	rm -f chess movegen.o board.o main.o uci.o