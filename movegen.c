#include "movegen.h"
#include <stdio.h>
#include <assert.h>

uint64_t knight_attacks[64];
uint64_t king_attacks[64];
uint64_t pawn_attacks[2][64];

uint64_t knightAttacks(int index){
    int rank = index / 8;
    int file = index % 8;
    //up 2 left 1
    uint64_t attacks = 0;
    if ((rank + 2 <= 7) && (file - 1 >= 0)){
        attacks = attacks | (1ULL << ((rank+2) * 8 + (file-1)));
    }
    //up 2 right 1
    if ((rank + 2 <= 7) && (file + 1 <= 7)){
        attacks = attacks | (1ULL << ((rank+2) * 8 + (file+1)));
    }
    //up 1 right 2
    if ((rank + 1 <= 7) && (file + 2 <= 7)){
        attacks = attacks | (1ULL << ((rank+1) * 8 + (file+2)));
    }
    //up 1 left 2
    if ((rank + 1 <= 7) && (file - 2 >= 0)){
        attacks = attacks | (1ULL << ((rank+1) * 8 + (file-2)));
    }
    //down 1 left 2
    if ((rank - 1 >= 0) && (file - 2 >= 0)){
        attacks = attacks | (1ULL << ((rank-1) * 8 + (file-2)));
    }
    //down 1 right 2
    if ((rank - 1 >= 0) && (file + 2 <= 7)){
        attacks = attacks | (1ULL << ((rank-1) * 8 + (file+2)));
    }
    //down 2 left 1
    if ((rank - 2 >= 0) && (file - 1 >= 0)){
        attacks = attacks | (1ULL << ((rank-2) * 8 + (file-1)));
    }
    //down 2 right 1
    if ((rank - 2 >= 0) && (file + 1 <= 7)){
        attacks = attacks | (1ULL << ((rank-2) * 8 + (file+1)));
    }
    return attacks;
}



uint64_t kingAttacks(int index){
    int rank = index / 8;
    int file = index % 8;

    uint64_t attacks = 0;

    //up
    if ((rank + 1 <= 7) && (file >= 0)){
        attacks = attacks | 1ULL << ((rank+1)*8+file);
    }
    //up 1 right 1
    if ((rank + 1 <= 7) && (file + 1 <= 7)){
        attacks = attacks | 1ULL << ((rank+1)*8+(file+1));
    }
    //right 1
    if ((rank <= 7) && (file + 1 <= 7)){
        attacks = attacks | 1ULL << ((rank)*8+(file+1));
    }
    //down 1 right 1
    if ((rank - 1 >= 0) && (file + 1 <= 7)){
        attacks = attacks | 1ULL << ((rank-1)*8+(file+1));
    }
    //down 1 
    if ((rank - 1 >= 0) && (file >= 0)){
        attacks = attacks | 1ULL << ((rank-1)*8+(file));
    }
    //down 1 left 1
    if ((rank - 1 >= 0) && (file - 1 >= 0)){
        attacks = attacks | 1ULL << ((rank-1)*8+(file-1));
    }
    //left 1
    if ((rank >= 0) && (file - 1 >= 0)){
        attacks = attacks | 1ULL << ((rank)*8+(file-1));
    }
    //up 1 left 1
    if ((rank + 1 <= 7) && (file - 1 >= 0)){
        attacks = attacks | 1ULL << ((rank+1)*8+(file-1));
    }

    return attacks;
}

uint64_t rookAttacks(int index, uint64_t blocked){
    int rank = index / 8;
    int file = index % 8;
    uint64_t attacks = 0;
    for (int i = file+1;i<=7;i++){
        int temp = rank * 8 + i;
        attacks = attacks | (1ULL << temp);
        if (blocked & (1ULL << temp)){
            break;
        }
    }
    for (int i = file-1;i>=0;i--){
        int temp = rank * 8 + i;
        attacks = attacks | (1ULL << temp);
        if (blocked & (1ULL << temp)){
            break;
        }
    }
    for (int i = rank+1;i<=7;i++){
        int temp = i * 8 + file;
        attacks = attacks | (1ULL << temp);
        if (blocked & (1ULL << temp)){
            break;
        }
    }
    for (int i = rank-1;i>=0;i--){
        int temp = i * 8 + file;
        attacks = attacks | (1ULL << temp);
        if (blocked & (1ULL << temp)){
            break;
        }
    }
    assert(!(attacks & (1ULL << index)));
    return attacks;
}

uint64_t bishopAttacks(int index, uint64_t blocked){
    int rank = index / 8;
    int file = index % 8;
    uint64_t attacks = 0;

    for (int i = 1;(rank+i <= 7) && (file+i <= 7);i++){
        int temp = (rank+i) * 8 + (file+i);
        attacks = attacks | (1ULL << temp);
        if (blocked & 1ULL << temp){
            break;
        }
    }
    for (int i = 1;(rank+i <= 7) && (file-i >= 0);i++){
        int temp = (rank+i) * 8 + (file-i);
        attacks = attacks | (1ULL << temp);
        if (blocked & 1ULL << temp){
            break;
        }
    }
    for (int i = 1;(rank-i >= 0) && (file-i >= 0);i++){
        int temp = (rank-i) * 8 + (file-i);
        attacks = attacks | (1ULL << temp);
        if (blocked & 1ULL << temp){
            break;
        }
    }
    for (int i = 1;(rank-i >= 0) && (file+i <= 7);i++){
        int temp = (rank-i) * 8 + (file+i);
        attacks = attacks | (1ULL << temp);
        if (blocked & 1ULL << temp){
            break;
        }
    }

    assert(!(attacks & 1ULL << index));
    return attacks;
}

uint64_t queenAttacks(int index, uint64_t blocked){
    uint64_t rook = rookAttacks(index,blocked);
    uint64_t bishop = bishopAttacks(index,blocked);
    uint64_t queen = rook | bishop;
    return queen;
}

uint64_t pawnAttacks(int index, int team){
    //White = 0 , Black = 1
    int rank  = index / 8;
    int file  = index % 8;
    uint64_t attacks = 0;

    if (team == 0){
        if ((rank + 1 <= 7) && (file + 1 <= 7)){
            attacks |= 1ULL << ((rank + 1) * 8 + (file + 1));
        }
        if ((rank + 1 <= 7) && (file - 1 >= 0)){
            attacks |= 1ULL << ((rank + 1) * 8 + (file - 1));
        }
    }
    else if (team == 1){
        if ((rank - 1 >= 0) && (file + 1 <= 7)){
            attacks |= 1ULL << ((rank - 1) * 8 + (file + 1));
        }
        if ((rank - 1 >= 0) && (file - 1 >= 0)){
            attacks |= 1ULL << ((rank - 1) * 8 + (file - 1));
        }
    }

    return attacks;

    
}

void initAttackTables(void){
    int knight_total = 0;
    int king_total = 0;
    int pawn_total = 0;

    for (int i = 0;i<64;i++){
        uint64_t knight_attack = knightAttacks(i);
        uint64_t knight_store = knight_attack;
        while (knight_store) { knight_store &= knight_store - 1; knight_total++; }
        knight_attacks[i] = knight_attack;

        uint64_t king_attack = kingAttacks(i);
        uint64_t king_store = king_attack;
        while (king_store) { king_store &= king_store - 1; king_total++;}
        king_attacks[i] = king_attack;
    }
    for (int j = 0; j <= 1; j++){
        for (int i = 0; i<64; i++){
            uint64_t pawn_attack = pawnAttacks(i,j);
            uint64_t pawn_store = pawn_attack;
            while (pawn_store) {pawn_store &= pawn_store - 1; pawn_total++;}
            pawn_attacks[j][i] = pawn_attack;
        }
    }
    assert(knight_total == 336);
    assert(king_total == 420);
    assert(pawn_total == 196);
}