#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>

struct Team{
    uint64_t pieces[6];
};

struct Board{
    struct Team w;
    struct Team b;
    char turn;
    char castle[4];
    int en_passant;
    int halfmove_clock;
    int fullmove_number;
};

struct Board setup(void);
uint64_t combineTeam(struct Team team);
void printBitBoard(uint64_t bb);
void printBoard(struct Board board);
struct Board clearBoard(struct Board board);
struct Board fillBoard(struct Board board, char FEN[]);
int fenDigits(char Fen[], int counter, int number);
void buildFen(struct Board board, char Fen[]);


#endif // BOARD_H