#ifndef MOVEGEN_H
#define MOVEGEN_H

#include <stdint.h>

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


#endif //MOVEGEN_H