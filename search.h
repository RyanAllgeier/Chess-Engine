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

#endif //SEARCH_H