CC = gcc
CFLAGS =  -Wall -Wextra -O2 -Wshadow

chess: main.o movegen.o board.o uci.o eval.o search.o
	$(CC) $(CFLAGS) main.o movegen.o board.o uci.o eval.o search.o -o chess

main.o: main.c movegen.h board.h uci.h eval.h search.h
	$(CC) $(CFLAGS) -c main.c

movegen.o: movegen.c movegen.h board.h
	$(CC) $(CFLAGS) -c movegen.c

board.o: board.c board.h
	$(CC) $(CFLAGS) -c board.c

uci.o: uci.c uci.h movegen.h board.h search.h
	$(CC) $(CFLAGS) -c uci.c

eval.o: eval.c eval.h board.h
	$(CC) $(CFLAGS) -c eval.c

search.o: search.c search.h board.h eval.h movegen.h
	$(CC) $(CFLAGS) -c search.c

.PHONY: clean
clean:
	rm -f chess movegen.o board.o main.o uci.o search.o eval.o