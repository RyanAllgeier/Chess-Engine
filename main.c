#include "board.h"
#include "movegen.h"
#include <stdio.h>

int main(void){
    //char Fen[] = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
    struct Board board = setup();
    struct MoveList list;
    list.count = 0;
    initAttackTables();
    struct Move move;
    move.start = 12;
    move.end = 20;
    move.promotion = 0;
    
    board = makeMove(board,move);
    printBoard(board);
    return 0;
}