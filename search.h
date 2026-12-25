#ifndef SEARCH_H
#define SEARCH_H
#include "board.h"
#include "movegen.h"

int negaMax(struct Board board, int depth,int alpha,int beta);
long now_ms();
struct Move findBestMove(struct Board board, int depth);
extern int node;
extern int stopped;
extern long deadline;
void captureScore(struct Board board, struct Move *move);
extern struct Move move_store;
void pickMove(int i, struct MoveList *list);
int quiesce(struct Board board, int alpha, int beta);

#endif //SEARCH_H