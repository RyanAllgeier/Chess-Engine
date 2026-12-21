#include <stdint.h> 
#include <stdio.h>

struct Team{
    uint64_t pieces[6];
    };

struct Board{
    struct Team w;
    struct Team b;
    };



struct Board setup(void){
    // Pieces Order: Pawns:Bishops:Knights:Rooks:Queens:King
    // Setup Function that sets array of bitboards with each pieces
    // starting positions

    struct Team w;
    w.pieces[0] = 0x000000000000FF00ULL;
    w.pieces[1] = 0x0000000000000024ULL;
    w.pieces[2] = 0x0000000000000042ULL;
    w.pieces[3] = 0x0000000000000081ULL;
    w.pieces[4] = 0x0000000000000008ULL;
    w.pieces[5] = 0x0000000000000010ULL;

    struct Team b;
    b.pieces[0] = 0x00FF000000000000ULL;
    b.pieces[1] = 0x2400000000000000ULL;
    b.pieces[2] = 0x4200000000000000ULL;
    b.pieces[3] = 0x8100000000000000ULL;
    b.pieces[4] = 0x0800000000000000ULL;
    b.pieces[5] = 0x1000000000000000ULL;

    struct Board board;
    board.w = w;
    board.b = b;

    return board;
}

void printBitBoard(uint64_t bb){
    //prints out bitboards pieces in 8x8 array
    for(int i=7;i>=0;i--){
        for (int j=0;j<8;j++){
            int index = j + i * 8;
            uint64_t shifted = bb >> index;
            uint64_t piece = shifted & 1;
            if (piece){
                printf("1");
            }
            else{
                printf(".");
            }
        }
        printf("\n");
    }

}

uint64_t combineTeam(struct Team team){
    // Combines Team into one bitboard then returns it
    uint64_t board= 0x0000000000000000ULL;
    for (int i = 0;i<6;i++){
        board |= team.pieces[i];
    }
    return board;
}

void printBoard(struct Board board){
    // Prints a full board with both teams and names pieces
    char w_names[6] = {'P','B','N','R','Q','K'};
    char b_names[6] = {'p','b','n','r','q','k'};

    uint64_t white = combineTeam(board.w);
    uint64_t black = combineTeam(board.b);

    for(int i=7;i>=0;i--){
        for (int j=0;j<8;j++){
            int index = j + i * 8;
            uint64_t shifted_w = white >> index;
            uint64_t shifted_b = black >> index;
            uint64_t in_white = shifted_w & 1;
            uint64_t in_black = shifted_b & 1;
            if (in_white){
                for(int k = 0;k<6;k++){
                    uint64_t shift_test = board.w.pieces[k] >> index;
                    uint64_t isin = shift_test & 1;
                    if (isin){
                        printf("%c",w_names[k]);
                        break;
                    }
                }
            }
            else if (in_black){
                for(int k = 0;k<6;k++){
                    uint64_t shift_test = board.b.pieces[k] >> index;
                    uint64_t isin = shift_test & 1;
                    if (isin){
                        printf("%c",b_names[k]);
                        break;
                    }
                }
            }
            else{
                printf(".");
            }
        }
        printf("\n");
    }
}

int main(void){
    struct Board board = setup();
    printBoard(board);
    return 0;
}