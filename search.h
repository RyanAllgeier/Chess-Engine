#ifndef SEARCH_H
#define SEARCH_H
#include "board.h"
#include "movegen.h"

struct Table_Entry{
    uint64_t hash;
    int depth;
    int score;
    struct Move move;
    int kind; //0 = exact ; 1 = lower bound ; 2 = upper bound
};

int negaMax(struct Board board, int depth,int alpha,int beta,int ply);
long now_ms();
struct Move findBestMove(struct Board board, int depth);
extern int node;
extern int stopped;
extern long deadline;
void captureScore(struct Board board, struct Move *move);
extern struct Move move_store;
void pickMove(int i, struct MoveList *list);
int quiesce(struct Board board, int alpha, int beta);
extern uint64_t move_history[10000];
extern int history_count;
extern struct Table_Entry table[1<<20];

#endif //SEARCH_H