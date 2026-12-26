#include "movegen.h"
#include <stdio.h>
#include <assert.h>
#include "board.h" 
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>


uint64_t knight_attacks[64];
uint64_t king_attacks[64];
uint64_t pawn_attacks[2][64];
uint64_t rand_piece_array[2][6][64];
uint64_t rand_turn = 0;
uint64_t rand_castle[4];
uint64_t rand_enpassant[8];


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

void indexToPosition(int index, char output[2]){
    char letter = index % 8 + 'a';
    char number = index / 8 + '1';
    output[0] = letter;
    output[1] = number;
}

void moveToText(int start, int end, char output[6],int promotion){
    char start_pos[2];
    indexToPosition(start,start_pos);
    char end_pos[2];
    indexToPosition(end,end_pos);
    output[0] = start_pos[0];
    output[1] = start_pos[1];
    output[2] = end_pos[0];
    output[3] = end_pos[1];
    char promo = '\0';
    if (promotion == 1){
        promo = 'b';
    }
    else if (promotion == 2){
        promo = 'n';
    }
    else if (promotion == 3){
        promo = 'r';
    }
    else if (promotion == 4){
        promo = 'q';
    }
    
    output[4] = promo;
    output[5] = '\0';
}  

void printMoveFromIndex(int start, int end, int promotion){
    char print[6];
    moveToText(start,end,print,promotion);
    printf("%s\n",print);
}

void printMove(struct Move move){
    printMoveFromIndex(move.start,move.end,move.promotion);
}

void addMove(struct MoveList *list, int start, int end, int promotion){
    assert(list->count < 256);
    struct Move move;
    move.start = start;
    move.end = end;
    move.promotion = promotion;
    move.score = 0;
    list->moves[list->count] = move;
    list->count += 1;
}

void makeMovesForTargets(struct MoveList *list, int start, uint64_t targets){
    for (int i = 0; i < 64; i++){
        if ((targets >> i) & 1ULL){
            addMove(list,start,i,0);
        }
    }
}

void generateKnightMoves(struct Board board, struct MoveList *list){
    if (board.turn == 'w'){
        uint64_t knights = board.w.pieces[2];
        uint64_t allies = combineTeam(board.w);
        for (int i = 0;i<64;i++){
            if((knights >> i) & 1ULL){
                uint64_t possible_attacks = knight_attacks[i];
                possible_attacks = possible_attacks & ~(allies);
                makeMovesForTargets(list,i,possible_attacks);
            }
        }
    }
    else if (board.turn == 'b'){
        uint64_t knights = board.b.pieces[2];
        uint64_t allies = combineTeam(board.b);
        for (int i = 0;i<64;i++){
            if((knights >> i) & 1ULL){
                uint64_t possible_attacks = knight_attacks[i];
                possible_attacks = possible_attacks & ~(allies);
                makeMovesForTargets(list,i,possible_attacks);
            }
        }
    }
}

void generateKingMoves(struct Board board, struct MoveList *list){
    uint64_t king = 0;
    uint64_t allies = 0;
    if (board.turn == 'w'){
        king = board.w.pieces[5];
        allies = combineTeam(board.w);
    }
    else if (board.turn == 'b'){
        king = board.b.pieces[5];
        allies = combineTeam(board.b);
    }
    for (int i = 0;i<64;i++){
        if((king >> i) & 1ULL){
            uint64_t possible_attacks = king_attacks[i];
            possible_attacks = possible_attacks & ~(allies);
            makeMovesForTargets(list,i,possible_attacks);
        }
    }
}

void generateRookMoves(struct Board board, struct MoveList *list){
    uint64_t rook = 0;
    uint64_t allies = 0;
    uint64_t blocked = combineTeam(board.w) | combineTeam(board.b);
    if (board.turn == 'w'){
        rook = board.w.pieces[3];
        allies = combineTeam(board.w);
    }
    else if (board.turn == 'b'){
        rook = board.b.pieces[3];
        allies = combineTeam(board.b);
    }
    for (int i = 0; i<64; i++){
        if ((rook >> i) & 1ULL){
            uint64_t possible_attacks = rookAttacks(i,blocked);
            possible_attacks = possible_attacks & ~(allies);
            makeMovesForTargets(list,i,possible_attacks);
        }
    }
}

void generateBishopMoves(struct Board board, struct MoveList *list){

    uint64_t bishop = 0;
    uint64_t allies = 0;
    uint64_t blocked = combineTeam(board.w) | combineTeam(board.b);
    if (board.turn == 'w'){
        bishop = board.w.pieces[1];
        allies = combineTeam(board.w);
    }
    else if (board.turn == 'b'){
        bishop = board.b.pieces[1];
        allies = combineTeam(board.b);
    }
    for (int i = 0; i<64; i++){
        if ((bishop >> i) & 1ULL){
            uint64_t possible_attacks = bishopAttacks(i,blocked);
            possible_attacks = possible_attacks & ~(allies);
            makeMovesForTargets(list,i,possible_attacks);
        }
    }
}

void generateQueenMoves(struct Board board, struct MoveList *list){

    uint64_t queen = 0;
    uint64_t allies = 0;
    uint64_t blocked = combineTeam(board.w) | combineTeam(board.b);
    if (board.turn == 'w'){
        queen = board.w.pieces[4];
        allies = combineTeam(board.w);
    }
    else if (board.turn == 'b'){
        queen = board.b.pieces[4];
        allies = combineTeam(board.b);
    }
    for (int i = 0; i<64; i++){
        if ((queen >> i) & 1ULL){
            uint64_t possible_attacks = queenAttacks(i,blocked);
            possible_attacks = possible_attacks & ~(allies);
            makeMovesForTargets(list,i,possible_attacks);
        }
    }
}

void generatePawnMoves(struct Board board, struct MoveList *list){
    uint64_t pawns = 0;
    uint64_t blocked = combineTeam(board.w) | combineTeam(board.b);
    int direction = 0;
    int starting_rank = 0;
    int team = -1;
    uint64_t enemies = 0;
    if (board.turn == 'w'){
        pawns = board.w.pieces[0];
        direction = 8;
        starting_rank = 1;
        enemies = combineTeam(board.b);
        team = 0;
    }
    else if (board.turn == 'b'){
        pawns = board.b.pieces[0];
        direction = -8;
        starting_rank = 6;
        enemies = combineTeam(board.w);
        team = 1;
    }
    //single push
    for (int i = 0; i < 64; i++){
        if ((pawns >> i) & 1ULL){
            if ((i+direction >= 0) && (i+direction <64)){
                int rank = (i + direction) / 8;
                if (!((blocked >> (i + direction)) & 1ULL)){
                    if ((rank == 0) | (rank == 7)){
                        for (int j = 1; j < 5; j++){
                            addMove(list,i,i+direction,j);
                        }
                }   
                    else{
                        addMove(list,i,i+direction,0);
                    }
                }
            }
        }
    }

    //double push
    for (int i = 0; i < 64; i++){
        if ((pawns >> i) & 1ULL){
            int rank = i / 8;
            if (rank == starting_rank){
                if (!((blocked >> (i+direction) & 1ULL))){
                    if (!((blocked >> (i+direction+direction) & 1ULL))){
                        addMove(list,i,i+direction+direction,0);
                    }
                }
            }
        }
    }

    //captures
    for (int i = 0; i < 64; i++){
        if ((pawns >> i) & 1ULL){
            uint64_t possible_attacks = pawn_attacks[team][i];
            if (board.en_passant != 99){
                if ((possible_attacks >> board.en_passant) & 1ULL){
                    addMove(list,i,board.en_passant,0);
                }
            }
            possible_attacks &= enemies;
            for (int j = 0; j < 64; j++){
                if ((possible_attacks >> j) & 1ULL){
                    int rank = j / 8;
                    if ((rank==0) || (rank==7)){
                        for (int k = 1; k < 5; k++){
                            addMove(list,i,j,k);
                        }
                    }
                    else{
                        addMove(list,i,j,0);
                    }
                }
            }
        }
    }
}
bool attackable(struct Board board, int index, int color){
    //Color == attacking color


    int opponent = -1;
    uint64_t blocked = combineTeam(board.w) | combineTeam(board.b);

    struct Team team;
    if (color == 0){
        opponent = 1;
        team = board.w;
    }
    else if (color == 1){
        opponent = 0;
        team = board.b;
    }
    assert(opponent != -1);
    
    uint64_t pawns = pawnAttacks(index,opponent);
    for (int i = 0; i < 64; i++){
        if (((pawns >> i) & 1ULL) && ((team.pieces[0] >> i) & 1ULL)){
            return true;
        }
    }
   
    uint64_t bishops = bishopAttacks(index,blocked);
    for (int i = 0; i < 64; i++){
        if (((bishops >> i) & 1ULL) && ((team.pieces[1] >> i) & 1ULL)){
            return true;
        }
    }
    uint64_t knights = knightAttacks(index);
    for (int i = 0; i < 64; i++){
        if (((knights >> i) & 1ULL) && ((team.pieces[2] >> i) & 1ULL)){
            return true;
        }
    }
    uint64_t rooks = rookAttacks(index,blocked);
    for (int i = 0; i < 64; i++){
        if (((rooks >> i) & 1ULL) && ((team.pieces[3] >> i) & 1ULL)){
            return true;
        }
    }
    uint64_t queen = queenAttacks(index,blocked);
    for (int i = 0; i < 64; i++){
        if (((queen >> i) & 1ULL) && ((team.pieces[4] >> i) & 1ULL)){
            return true;
        }
    }
    uint64_t king = kingAttacks(index);
    for (int i = 0; i < 64; i++){
        if (((king >> i) & 1ULL) && ((team.pieces[5] >> i) & 1ULL)){
            return true;
        }
    }
    return false;
}

void generateCastleMoves(struct Board board, struct MoveList *list){
    uint64_t full_board = combineTeam(board.w) | combineTeam(board.b);
    if (board.turn == 'w'){
        if (board.castle[0] == 'K'){
            //empty spots
            if ((!((full_board >> 5) & 1ULL)) && (!((full_board >> 6) & 1ULL))){
                //rook still there
                if ((board.w.pieces[3] >> 7) & 1ULL){
                    //doesnt pass through attackable squares
                    if (!(attackable(board,4,1)) && !(attackable(board,5,1)) && !(attackable(board,6,1))){
                        addMove(list,4,6,0); //kings move
                }
            }
        }
    }
        if (board.castle[1] == 'Q'){
            //empty spots
            if ((!((full_board >> 1) & 1ULL)) && (!((full_board >> 2) & 1ULL)) && (!((full_board >> 3) & 1ULL))){
                //rook still there
                if ((board.w.pieces[3] >> 0) & 1ULL){
                    //doesnt pass through attackable squares
                    if (!(attackable(board,2,1)) && !(attackable(board,3,1)) && !(attackable(board,4,1))){
                        addMove(list,4,2,0); //kings move
                }
            }
        }
    }
        }    
    if (board.turn == 'b'){
        if (board.castle[2] == 'k'){
            //empty spots
            if ((!((full_board >> 62) & 1ULL)) && (!((full_board >> 61) & 1ULL))){
                //rook still there
                if ((board.b.pieces[3] >> 63) & 1ULL){
                    //doesnt pass through attackable squares
                    if (!(attackable(board,62,0)) && !(attackable(board,61,0)) && !(attackable(board,60,0))){
                        addMove(list,60,62,0);
                }
            }
        }
    }
        
        if (board.castle[3] == 'q'){
            //empty spots
            if ((!((full_board >> 59) & 1ULL)) && (!((full_board >> 58) & 1ULL)) && (!((full_board >> 57) & 1ULL))){
                //rook still there
                if ((board.b.pieces[3] >> 56) & 1ULL){
                    //doesnt pass through attackable squares
                    if (!(attackable(board,60,0)) && !(attackable(board,59,0)) && !(attackable(board,58,0))){
                        addMove(list,60,58,0);
                }
            }
        }
    }
}
}
struct Board makeMove(struct Board board, struct Move move){
    int starting_piece_type = -1;
    int enemy_piece_type = -1;
    if (board.turn == 'w'){
        for (int i = 0; i < 6; i++){
            if ((board.w.pieces[i] >> move.start) & 1ULL){
                starting_piece_type = i;
                break;
            }
        }
        assert(starting_piece_type != -1);
        board.w.pieces[starting_piece_type] &= ~(1ULL << move.start);
        if (move.promotion == 0){
            board.w.pieces[starting_piece_type] |= (1ULL << move.end);
        }
        else{
            board.w.pieces[move.promotion] |= (1ULL << move.end);
        }
        if (starting_piece_type == 0){
            board.halfmove_clock = 0;
        }
        else{
            board.halfmove_clock += 1;
        }
        uint64_t enemy = combineTeam(board.b);
        if ((enemy >> move.end) & 1ULL) {
            board.halfmove_clock = 0;
            for (int i = 0; i < 6; i++){
                if ((board.b.pieces[i] >> move.end) & 1ULL){
                    enemy_piece_type = i;
                }
            }
            assert(enemy_piece_type != -1);
            if (enemy_piece_type == 3){
                if (move.end == 63){
                    board.castle[2] = '-';
                }
                else if(move.end == 56){
                    board.castle[3] = '-';
                }
            }
            board.b.pieces[enemy_piece_type] &= ~(1ULL << move.end);
        }
        if (board.en_passant != 99){
            if (starting_piece_type == 0){
                if (board.en_passant == move.end){
                    board.b.pieces[0] &= ~(1ULL << (move.end - 8));
                }
            }
        }
        if ((move.end - move.start) == 16){
            if (starting_piece_type == 0){
                board.en_passant = move.end - 8;
            }
            else{
                board.en_passant = 99;
            }
        }
        else{
            board.en_passant = 99;
        }
        if (starting_piece_type == 5){
            if ((move.start - move.end) == 2){
                board.w.pieces[3] &= ~(1ULL << 0);
                board.w.pieces[3] |= (1ULL << 3);
                board.castle[1] = '-';
                board.castle[0] = '-';
            }
            else if((move.start - move.end) == -2){
                board.w.pieces[3] &= ~(1ULL << 7);
                board.w.pieces[3] |= (1ULL << 5);
                board.castle[0] = '-';
                board.castle[1] = '-';
            }
            else{
                board.castle[0] = '-';
                board.castle[1] = '-';
            }
        }
        if (starting_piece_type == 3){
            if (move.start == 0){
                board.castle[1] = '-';
            }
            else if (move.start == 7){
                board.castle[0] = '-';
            }
        }
        board.turn = 'b';
    }
    else if (board.turn == 'b'){
        for (int i = 0; i < 6; i++){
            if ((board.b.pieces[i] >> move.start) & 1ULL){
                starting_piece_type = i;
                break;
            }
        }
        assert(starting_piece_type != -1);
        board.b.pieces[starting_piece_type] &= ~(1ULL << move.start);
        if (move.promotion == 0){
            board.b.pieces[starting_piece_type] |= (1ULL << move.end);
        }
        else{
            board.b.pieces[move.promotion] |= (1ULL << move.end);
        }
        if (starting_piece_type == 0){
            board.halfmove_clock = 0;
        }
        else{
            board.halfmove_clock += 1;
        }
        uint64_t enemy = combineTeam(board.w);
        if ((enemy >> move.end) & 1ULL) {
            board.halfmove_clock = 0;
            for (int i = 0; i < 6; i++){
                if ((board.w.pieces[i] >> move.end) & 1ULL){
                    enemy_piece_type = i;
                }
            }
            assert(enemy_piece_type != -1);
            if (enemy_piece_type == 3){
                if (move.end == 0){
                    board.castle[1] = '-';
                }
                else if(move.end == 7){
                    board.castle[0] = '-';
                }
            }
            board.w.pieces[enemy_piece_type] &= ~(1ULL << move.end);
        }
        if (board.en_passant != 99){
            if (starting_piece_type == 0){
                if (board.en_passant == move.end){
                    board.w.pieces[0] &= ~(1ULL << (move.end + 8));
                }
            }
        }
        if ((move.end - move.start) == -16){
            if (starting_piece_type == 0){
                board.en_passant = move.end + 8;
            }
            else{
                board.en_passant = 99;
            }
        }
        else{
            board.en_passant = 99;
        }
        if (starting_piece_type == 5){
            if ((move.start - move.end) == 2){
                //move rook from 56 to 59
                board.b.pieces[3] &= ~(1ULL << 56);
                board.b.pieces[3] |= (1ULL << 59);
                board.castle[3] = '-';
                board.castle[2] = '-';
            }
            else if((move.start - move.end) == -2){
                board.b.pieces[3] &= ~(1ULL << 63);
                board.b.pieces[3] |= (1ULL << 61);
                board.castle[2] = '-';
                board.castle[3] = '-';
            }
            else{
                board.castle[2] = '-';
                board.castle[3] = '-';
            }
        }
        if (starting_piece_type == 3){
            if (move.start == 63){
                board.castle[2] = '-';
            }
            else if (move.start == 56){
                board.castle[3] = '-';
            }
        }

        board.turn = 'w';
        board.fullmove_number += 1;
    }

    return board;
}

bool isLegal(struct Board *board, struct Move move){
    struct Board temp_board = *board;
    temp_board = makeMove(temp_board,move);
    int team = -1;
    uint64_t king = 0;
    if (temp_board.turn == 'w'){
        team = 0;
        king = __builtin_ctzll(temp_board.b.pieces[5]);
    }
    else if (temp_board.turn == 'b'){
        team = 1;
        king = __builtin_ctzll(temp_board.w.pieces[5]);
    }
    return !(attackable(temp_board,king,team));
}

void allMoves(struct Board board, struct MoveList *list){
    generatePawnMoves(board,list);
    generateBishopMoves(board,list);
    generateKnightMoves(board,list);
    generateRookMoves(board,list);
    generateQueenMoves(board,list);
    generateKingMoves(board,list);
    generateCastleMoves(board,list);
    struct MoveList new_list;
    new_list.count = 0;
    for (int i = 0; i<list->count; i++){
        if (isLegal(&board,list->moves[i])){
            new_list.moves[new_list.count] = list->moves[i];
            new_list.count += 1;
        }
    }
    *list = new_list;
}

uint64_t perft(int depth, struct Board board){
    if (depth == 0) {
        return 1;
    }
    uint64_t total = 0;
    struct MoveList list;
    list.count = 0;
    allMoves(board,&list);
    for (int i = 0; i < list.count; i++){
        struct Board new_board = makeMove(board,list.moves[i]);
        total += perft(depth-1,new_board);
    }
    return total;
}

bool isCheckMate(struct Board board, struct MoveList *list){
    uint64_t king = 0;
    int enemy = -1;
    if (board.turn == 'w'){
        enemy = 1;
        king = __builtin_ctzll(board.w.pieces[5]);
    }
    else if (board.turn == 'b'){
        enemy = 0;
        king = __builtin_ctzll(board.b.pieces[5]);
    }
    return (list->count == 0) && attackable(board, king, enemy);
}

bool isStaleMate(struct Board board, struct MoveList *list){
    uint64_t king = 0;
    int enemy = -1;
    if (board.turn == 'w'){
        enemy = 1;
        king = __builtin_ctzll(board.w.pieces[5]);
    }
    else if (board.turn == 'b'){
        enemy = 0;
        king = __builtin_ctzll(board.b.pieces[5]);
    }
    return (list->count == 0) && !(attackable(board, king, enemy));
}

bool textToMove(char text[],struct MoveList *list,struct Move *new_move){
    for (int i = 0; i < list->count;i++){
        struct Move move = list->moves[i];
        char new_text[6];
        moveToText(move.start,move.end,new_text,move.promotion);
        if (!(strcmp(text,new_text))){
            *new_move = move;
            return true;
        }
    }
    return false;
}
uint64_t rand64(void){
        uint64_t piece = rand();
        piece = piece << 31;
        piece ^= rand();
        piece = piece << 31;
        piece ^= rand();
        return piece;
}

void fillRandPieces(void){
    srand(12345);
    for(int i = 0; i < 2;i++){
        for(int j = 0; j < 6; j++){
            for (int k = 0; k<64;k++){
                rand_piece_array[i][j][k] = rand64();
            }
        }
    }
    rand_turn = rand64();
    for(int i = 0; i<4;i++){
        rand_castle[i] = rand64();
    }
    for(int i = 0; i<8;i++){
        rand_enpassant[i] = rand64();
    }

}

uint64_t hash(struct Board board){
    uint64_t hash = 0;

    for (int i = 0; i < 6; i++){
        uint64_t piece = board.w.pieces[i];
        int shifted = 0;
        while(piece > 0){
            shifted = __builtin_ctzll(piece);
            piece = piece & (piece - 1);
            hash ^= rand_piece_array[0][i][shifted];
        }
    }
    for (int i = 0; i < 6; i++){
        uint64_t piece = board.b.pieces[i];
        int shifted = 0;
        while(piece > 0){
            shifted = __builtin_ctzll(piece);
            piece = piece & (piece - 1);
            hash ^= rand_piece_array[1][i][shifted];
        }
    }
    if (board.turn == 'w'){
        hash ^= rand_turn;
    }
    if(board.castle[0] == 'K'){
        hash ^= rand_castle[0];
    }
    if(board.castle[1] == 'Q'){
        hash ^= rand_castle[1];
    }
    if(board.castle[2] == 'k'){
        hash ^= rand_castle[2];
    }
    if(board.castle[3] == 'q'){
        hash ^= rand_castle[3];
    }
    if(board.en_passant != 99){
        int file = board.en_passant % 8;
        hash ^= rand_enpassant[file];
    }
    return hash;
}