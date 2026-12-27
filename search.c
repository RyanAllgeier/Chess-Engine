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
struct Move move_store;

uint64_t move_history[10000];
int history_count = 0;
struct Table_Entry table[1<<20];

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

void pickMove(int i, struct MoveList *list){
    int high_index = -1;
    int high_score = -100000000;
    for(int j = i; j<list->count;j++){
            int curr_score = list->moves[j].score;
            if (curr_score > high_score){
                high_score = curr_score;
                high_index = j;
            }
        }
    assert(high_index != -1);
    struct Move temp = list->moves[i];
    list->moves[i] = list->moves[high_index];
    list->moves[high_index] = temp;
} 

int quiesce(struct Board board, int alpha, int beta){
    node += 1;
    
    if (stopped == 1){
        return 0;
    }  
    if (node % 2048 == 0){
        if (deadline < now_ms()){
            stopped = 1;
        }
    }
    int best = evaluate(board);
    if (best >= beta){
        return best;
    }
    if (best > alpha){
        alpha = best;
    }
    struct MoveList list;
    list.count = 0;
    allMoves(board,&list);
    for (int i = 0; i < list.count; i++){
        captureScore(board,&list.moves[i]);
    }
    for(int i = 0; i < list.count;i++){
        int temp = -100000000;
        pickMove(i,&list);
        if(list.moves[i].score > -1000){
            struct Board new_board = makeMove(board,list.moves[i]);
            temp = quiesce(new_board,-beta,-alpha) * -1;
            if (temp > best){
                best = temp;
            }
        }
        else{
            break;
        }
        if (temp >= beta){
            return temp;
        }
        if (temp > alpha){
            alpha = temp;
        }
    }
    return best;
}

int negaMax(struct Board board,int depth,int alpha, int beta, int ply){
    node += 1;
    
    if (stopped == 1){
        return 0;
    }  
    if (node % 2048 == 0){
        if (deadline < now_ms()){
            stopped = 1;
        }
    }
    
    struct MoveList list;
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
    if (board.halfmove_clock >= 100){
        return 0;
    }
    uint64_t hash_t = hash(board);
    int slot = history_count + ply - 1;
        for(int i = 2; i <= board.halfmove_clock && slot - i >= 0; i += 2){
            if (hash_t == move_history[slot - i]){
               return 0;
            }
        }
        move_history[slot] = hash_t;
    if (depth == 0){
        return quiesce(board,alpha,beta);
    }
    for(int i = 0; i<list.count;i++){
        captureScore(board,&list.moves[i]);
    }
    
    if (table[hash_t % (1<<20)].hash == hash_t){
        int hash_depth = table[hash_t % (1<<20)].depth;
        int kind = table[hash_t % (1<<20)].kind;
        int hash_score = table[hash_t % (1<<20)].score;
        
        if (hash_depth >= depth){
            if(hash_score > 900000){
                hash_score += depth;
                }
            else if(hash_score < -900000){
                hash_score -= depth;
            }
            if(kind == 0){
                return hash_score;
            }
            else if (kind == 1){
                if (hash_score >= beta){
                    return hash_score;
                }
            }
            else if (kind == 2){
                if (hash_score <= alpha){
                    return hash_score;
                }
            }
        }
        struct Move table_move = table[hash_t % (1<<20)].move;
        for(int i = 0; i<list.count;i++){
            struct Move move = list.moves[i];
            if (move.start == table_move.start && move.end == table_move.end && move.promotion == table_move.promotion){
                list.moves[i].score = 10000000;
                break;
            }
    }
}
    int alpha_store = alpha;
    struct Move best_move;
    best_move.start = -1;
    best_move.end = -1;
    best_move.score = 0;
    best_move.promotion = -1;
    for(int i = 0;i<list.count;i++){
        //find highest score and swap into i
        pickMove(i,&list);

        

        struct Board temp_board = makeMove(board,list.moves[i]);
        struct Move temp_move = list.moves[i];
        int score = -1 * (negaMax(temp_board,depth-1,-1*beta,-1*alpha,ply+1));
        if (score > best){
            best = score;
            best_move = temp_move;
            if (alpha < best){
                alpha = best;
            }
            if (alpha >= beta){
                break;
            }
        }
    }
    assert(best_move.promotion != -1);
    if (stopped == 0){
        struct Table_Entry new_position;
        new_position.depth = depth;
        new_position.hash = hash_t;
        new_position.move = best_move;
        new_position.score = best;
        if(new_position.score > 900000){
            new_position.score -= depth;
        }
        else if(new_position.score < -900000){
            new_position.score += depth;
        }
        if (best >= beta){
            new_position.kind = 1;
        }
        else if (best <= alpha_store){
            new_position.kind = 2;
        }
        else{
            new_position.kind = 0;
        }
        table[hash_t % (1<<20)] = new_position;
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
    for(int i = 0; i<list.count;i++){
        captureScore(board,&list.moves[i]);
    }
    for(int i = 0; i<list.count;i++){
        struct Move move = list.moves[i];
        if (move.start == move_store.start && move.end == move_store.end && move.promotion == move_store.promotion){
            list.moves[i].score = 10000000;
            break;
        }
    }
    for(int i = 0;i<list.count;i++){
        pickMove(i,&list);
        struct Board temp_board = makeMove(board,list.moves[i]);
        int score = -1 * (negaMax(temp_board,depth-1,beta*-1,alpha*-1,1));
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
    if (stopped == 0){
        move_store = best_move;
    }
    return best_move;
}
