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

    printf("%ld\n",isCheckMate(new_board,&list));
    printf("%ld\n",isStaleMate(new_board,&list));
    return 0;
}