#ifndef MOVEGEN_H
#define MOVEGEN_H
#include "board.h"
#include <stdint.h>
#include <stdbool.h>

struct Move{
    int start; //start index
    int end; //ending index
    int promotion; //to signal what a pawn turns into
    int score; 
};

struct MoveList{
    struct Move moves[256]; 
    int count; 
};

uint64_t knightAttacks(int index);
extern uint64_t knight_attacks[64];
void initAttackTables(void);
uint64_t kingAttacks(int index);
extern uint64_t king_attacks[64];
uint64_t rookAttacks(int index, uint64_t blocked);
uint64_t bishopAttacks(int index, uint64_t blocked);
uint64_t queenAttacks(int index, uint64_t blocked);
extern uint64_t pawn_attacks[2][64];
uint64_t pawnAttacks(int index, int team);
void indexToPosition(int index, char output[2]);
void moveToText(int start, int end, char output[6], int promotion);
void printMoveFromIndex(int start, int end, int promotion);
void printMove(struct Move move);
void addMove(struct MoveList *list, int start, int end, int promotion);
void generateKnightMoves(struct Board board, struct MoveList *list); 
void generateKingMoves(struct Board board, struct MoveList *list);
void makeMovesForTargets(struct MoveList *list, int start, uint64_t targets);
void generateRookMoves(struct Board board, struct MoveList *list);
void generateBishopMoves(struct Board board, struct MoveList *list);
void generateQueenMoves(struct Board board, struct MoveList *list);
void generatePawnMoves(struct Board board, struct MoveList *list);
void allMoves(struct Board board, struct MoveList *list);
struct Board makeMove(struct Board board, struct Move move);
bool attackable(struct Board board, int index, int color);
uint64_t perft(int depth, struct Board board);
void generateCastleMoves(struct Board board, struct MoveList *list);
bool isLegal(struct Board *board, struct Move move);
bool isCheckMate(struct Board board, struct MoveList *list);
bool isStaleMate(struct Board board, struct MoveList *list);
bool textToMove(char text[],struct MoveList *list,struct Move *new_move);
void fillRandPieces(void);
extern uint64_t rand_piece_array[2][6][64];
extern uint64_t rand_turn;
extern uint64_t rand_castle[4];
extern uint64_t rand_enpassant[8];
uint64_t rand64(void);
uint64_t hash(struct Board board);

#endif //MOVEGEN_H