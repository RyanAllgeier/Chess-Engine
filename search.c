#include "search.h"
#include "eval.h"
#include "board.h"
#include "movegen.h"
#include <time.h>

long deadline = 0;
int stopped = 0;
int node = 0;

long now_ms(){
    struct timespec time;
    clock_gettime(CLOCK_MONOTONIC,&time);
    return (time.tv_sec * 1000 + time.tv_nsec / 1000000);
}

int negaMax(struct Board board,int depth,int alpha, int beta){
    if (stopped == 1){
        return 0;
    }  
    if (node % 2048 == 0){
        if (deadline < now_ms()){
            stopped = 1;
        }
    }
    
    
    struct MoveList list;
    node += 1;
    int best = -10000000;
    list.count = 0;
    allMoves(board,&list);
    if (list.count == 0){
        if (isCheckMate(board,&list)){
            return -1000000 - depth;
        }
        else{
            return 0;
        }
    }
    if (depth == 0){
        return evaluate(board);
    }
    for(int i = 0;i<list.count;i++){
        struct Board temp_board = makeMove(board,list.moves[i]);
        int score = -1 * (negaMax(temp_board,depth-1,-1*beta,-1*alpha));
        if (score > best){
            best = score;
            if (alpha < best){
                alpha = best;
            }
            if (alpha >= beta){
                break;
            }
        }
    }
    return best;
}

struct Move findBestMove(struct Board board,int depth){
    struct MoveList list;
    int best = -10000000;
    list.count = 0;
    allMoves(board,&list);
    struct Move best_move;
    int alpha = -10000000;
    int beta = 10000000;
    for(int i = 0;i<list.count;i++){
        struct Board temp_board = makeMove(board,list.moves[i]);
        int score = -1 * (negaMax(temp_board,depth-1,beta*-1,alpha*-1));
        if (score > best){
            best = score;
            best_move = list.moves[i];
            if (alpha < best){
                alpha = best;
            }
            if (alpha > beta){
                break;
            }
        }
    }
    return best_move;
}