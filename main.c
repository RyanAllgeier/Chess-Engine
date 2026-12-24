#include "board.h"
#include "movegen.h"
#include "uci.h"
#include "eval.h"
#include <stdio.h>
#include "search.h"

int main(void){
    initAttackTables();
    struct Board board = setup();
    struct MoveList list;
    char Fen[] = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNB1KBNR b KQkq - 0 1";
    printf("%d\n",negaMax(board,3));
    uciLoop();
    return 0;
}