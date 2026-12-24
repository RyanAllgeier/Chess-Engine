#include "search.h"
#include "eval.h"
#include "board.h"
#include "movegen.h"

int node = 0;

int negaMax(struct Board board,int depth){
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
        int score = -1 * (negaMax(temp_board,depth-1));
        if (score > best){
            best = score;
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
    for(int i = 0;i<list.count;i++){
        struct Board temp_board = makeMove(board,list.moves[i]);
        int score = -1 * (negaMax(temp_board,depth-1));
        if (score > best){
            best = score;
            best_move = list.moves[i];
        }
    }
    return best_move;
}