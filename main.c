#include "board.h"
#include "movegen.h"
#include <stdio.h>

int main(void){
    char Fen[] = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";
    struct Board board = setup();
    struct MoveList list;
    list.count = 0;
    initAttackTables();
    struct Move move;
    move.start = 12;
    move.end = 20;
    move.promotion = 0;
    struct Board new_board = fillBoard(board,Fen);

    printf("%ld\n",perft(5,new_board));
    return 0;
}