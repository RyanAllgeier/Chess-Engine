#ifndef SEARCH_H
#define SEARCH_H
#include "board.h"
#include "movegen.h"

int negaMax(struct Board board, int depth,int alpha,int beta);
struct Move findBestMove(struct Board board, int depth);
extern int node;

#endif //SEARCH_H