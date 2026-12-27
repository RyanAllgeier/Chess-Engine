#include "board.h"
#include <assert.h>
#include "movegen.h"

int main(void){
    initAttackTables();
    fillRandPieces();
    struct Board board = setup();
    assert(perft(1,board) == 20);
    assert(perft(2,board) == 400);
    assert(perft(3,board) == 8902);
    assert(perft(4,board) == 197281);
    assert(perft(5,board) == 4865609);

    char fen[] = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";
    board = fillBoard(board,fen);

    assert(perft(1,board) == 48);
    assert(perft(2,board) == 2039);
    assert(perft(3,board) == 97862);
    assert(perft(4,board) == 4085603);
    

    return 0;
}