#include "search.h"
#include "eval.h"
#include "board.h"
#include "movegen.h"
#include <time.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>

long deadline = 0;
int stopped = 0;
int node = 0;

void captureScore(struct Board board, struct Move *move){
    struct Team enemy;
    struct Team team;
    int score[6] = {100,330,320,500,900,1000};
    if (board.turn == 'w'){
        team = board.w;
        enemy = board.b;
    }
    else if(board.turn == 'b'){
        team = board.b;
        enemy = board.w;
    }
    int enemy_type = -1;
    int piece_type = -1;
    uint64_t enemy_board = combineTeam(enemy);
    if (((enemy_board >> move->end) & 1ULL) || ((board.en_passant != 99) &&((move->end == board.en_passant)))){
        for (int i = 0;i<6;i++){
            if ((enemy.pieces[i] >> move->end) & 1ULL){
                enemy_type = i;
                break;
            }
        }
        for (int i = 0;i<6;i++){
            if ((team.pieces[i] >> move->start) & 1ULL){
                piece_type = i;
                break;
            }
        }
        if (enemy_type == -1){
            if (move->end == board.en_passant && piece_type == 0){
                move->score = ((score[0] * 10) - score[piece_type]); // enpassant
                return;
            }
            else{
                move->score = -1000;
                return;
            }
        }
        move->score = ((score[enemy_type] * 10)- score[piece_type]);
        return;
    }
    
    move->score = -1000; // quiet move
    return;
}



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
    for(int i = 0; i<list.count;i++){
        captureScore(board,&list.moves[i]);
    }
    
    for(int i = 0;i<list.count;i++){
        //find highest score and swap into i
        int high_score = -1000000000;
        int high_index = -1;
        for(int j = i; j<list.count;j++){
            int curr_score = list.moves[j].score;
            if (curr_score > high_score){
                high_score = curr_score;
                high_index = j;
            }
        }
        struct Move temp = list.moves[i];
        list.moves[i] = list.moves[high_index];
        list.moves[high_index] = temp;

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
    printf("info string score: %d\n",best);
    return best_move;
}