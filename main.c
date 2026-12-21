#include "board.h"
#include <stdio.h>
int main(void){
    struct Board board;
    //char Fen[] = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
    struct Board board2 = setup();
    char Fen[128];
    buildFen(board2,Fen);
    printf("%s\n",Fen);

    return 0;
}