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
        int index = 0;
        while(piece > 0){
            index = __builtin_ctzll(piece);
            piece = piece & (piece - 1);
            total += score[i];
            int rank = index / 8;
            int file = index % 8;
            if (i == 0){
                if (file <= 3){
                    total += file * 10;
                }
                else{
                    total += (7 - file) * 10;
                }
                if (board.turn == 'w'){
                    total += (rank - 1) * 10;
                }
                else if (board.turn == 'b'){
                    total += (6 - rank) * 10;
                }
            }
            if (1<=i && i<=4){
                if(rank <= 3){
                    total += rank * 10;
                }
                else{
                    total += (7 - rank) * 10;
                }
                if(file <= 3){
                    total += file * 10;
                }
                else{
                    total += (7 - file) * 10;
                }
            }
        }
        uint64_t notmy_piece = notmy_team.pieces[i];
        index = 0;
        while(notmy_piece > 0){
            index = __builtin_ctzll(notmy_piece); 
            notmy_piece = notmy_piece & (notmy_piece - 1);
            total -= score[i];
            int rank = index / 8;
            int file = index % 8;
            if (i == 0){
                if (file <= 3){
                    total -= file * 10;
                }
                else{
                    total -= (7 - file) * 10;
                }
                if (board.turn == 'w'){
                    total -= (6 - rank) * 10;
                }
                else if (board.turn == 'b'){
                    total -= (rank - 1) * 10;
                }
            }
            if (1<=i && i<=4){
                if(rank <= 3){
                    total -= rank * 10;
                }
                else{
                    total -= (7 - rank) * 10;
                }
                if(file <= 3){
                    total -= file * 10;
                }
                else{
                    total -= (7 - file) * 10;
                }
            }
        }
        
    }
    return total;
}