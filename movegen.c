#include "movegen.h"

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