#include "board.h"
#include "movegen.h"
#include "uci.h"
#include "eval.h"
#include <stdio.h>

int main(void){
    initAttackTables();
    struct Board board = setup();
    char Fen[] = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNB1KBNR b KQkq - 0 1";
    board = fillBoard(board,Fen);
    printf("%d\n",evaluate(board));
    uciLoop();
    return 0;
}