#include "board.h"
#include "movegen.h"
#include <stdio.h>

int main(void){
    char Fen[] = "rnb1kbnr/pppp1ppp/8/4p3/6Pq/5P2/PPPPP2P/RNBQKBNR w KQkq - 1 3";
    struct Board board = setup();
    struct MoveList list;
    list.count = 0;
    initAttackTables();
    struct Move move;
    move.start = 12;
    move.end = 20;
    move.promotion = 0;
    struct Board new_board = fillBoard(board,Fen);

    allMoves(board,&list);
    char text[] = "e2e5";
    bool dc = textToMove(text,&list,&move);
    printMoveFromIndex(52, 60, 4);
    if (dc){
        printf("%d\n",move.start);
    }
    return 0;
}