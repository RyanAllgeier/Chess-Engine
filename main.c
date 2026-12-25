#include "board.h"
#include "movegen.h"
#include "uci.h"
#include "eval.h"
#include <stdio.h>
#include "search.h"

int main(void){
    initAttackTables();
    fillRandPieces();
    uciLoop();
    return 0;
}