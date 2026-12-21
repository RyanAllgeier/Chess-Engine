#ifndef MOVEGEN_H
#define MOVEGEN_H

#include <stdint.h>

uint64_t knightAttacks(int index);
extern uint64_t knight_attacks[64];
void initAttackTables(void);
uint64_t kingAttacks(int index);
extern uint64_t king_attacks[64];

#endif //MOVEGEN_H