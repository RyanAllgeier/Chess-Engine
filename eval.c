#include "eval.h"
#include "board.h"
#include <assert.h>
#include <stdint.h>


int evaluate(struct Board board){
    int total = 0;
    int score[5] = {100,330,320,500,900};
    struct Team my_team;
    struct Team notmy_team;
    if(board.turn == 'w'){
        my_team = board.w;
        notmy_team = board.b;
    }
    else if(board.turn == 'b') {
        my_team = board.b;
        notmy_team = board.w;
    }
    for (int i = 0; i<5; i++){
        uint64_t piece = my_team.pieces[i];
        while(piece > 0){
            int shift = __builtin_ctzll(piece);
            piece = piece >> (shift+1);
            total += score[i];
        }
        uint64_t notmy_piece = notmy_team.pieces[i];
        while(notmy_piece > 0){
            int shift = __builtin_ctzll(notmy_piece);
            notmy_piece = notmy_piece >> (shift+1);
            total -= score[i];
        }
    }
    return total;
}