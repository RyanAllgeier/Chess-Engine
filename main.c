#include "board.h"
#include "movegen.h"
#include <stdio.h>

int main(void){
    //char Fen[] = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
    struct Board board2 = setup();
    initAttackTables();
    printBitBoard(rookAttacks(28,board2.w.pieces[0]));
    return 0;
}