#include <stdint.h> 
#include <stdio.h>

struct Team{
    uint64_t pieces[6];
    };

struct Board{
    struct Team w;
    struct Team b;
    char turn;
    char castle[4];
    int en_passant;
    int halfmove_clock;
    int fullmove_number;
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
struct Board clearBoard(struct Board board){
    for (int i = 0;i<6;i++){
        board.w.pieces[i] = 0x0000000000000000ULL;
        board.b.pieces[i] = 0x0000000000000000ULL;
    }
    for (int i = 0;i<4;i++){
        board.castle[i] = '-';
    }
    board.en_passant = 99;
    board.halfmove_clock = 0;
    board.fullmove_number = 0;
    board.turn = '-';
    return board;
}

struct Board fillBoard(struct Board board, char FEN[]){
    // Fills Board with data from FEN string
    board = clearBoard(board);
    int rank = 7;
    int file = 0;
    int struc = 0;
    for (int i=0;FEN[i]!='\0';i++){
        if (FEN[i] == ' '){
            struc += 1;
            continue;
        }
        if (struc == 0){
            if (FEN[i] == '/'){
                rank -= 1;
                file = 0;
                continue;
            }
            uint64_t pos = 1ULL << (file + rank * 8);

            if (FEN[i] == 'P'){
                board.w.pieces[0] |= pos;
                file += 1;
            }
            else if (FEN[i] == 'B'){
                board.w.pieces[1] |= pos;
                file += 1;
            }
            else if (FEN[i] == 'N'){
                board.w.pieces[2] |= pos;
                file += 1;
            }
            else if (FEN[i] == 'R'){
                board.w.pieces[3] |= pos;
                file += 1;
            }
            else if (FEN[i] == 'Q'){
                board.w.pieces[4] |= pos;
                file += 1;
            }
            else if (FEN[i] == 'K'){
                board.w.pieces[5] |= pos;
                file += 1;
            }
            else if (FEN[i] == 'p'){
                board.b.pieces[0] |= pos;
                file += 1;
            }
            else if (FEN[i] == 'b'){
                board.b.pieces[1] |= pos;
                file += 1;
            }
            else if (FEN[i] == 'n'){
                board.b.pieces[2] |= pos;
                file += 1;
            }
            else if (FEN[i] == 'r'){
                board.b.pieces[3] |= pos;
                file += 1;
            }
            else if (FEN[i] == 'q'){
                board.b.pieces[4] |= pos;
                file += 1;
            }
            else if (FEN[i] == 'k'){
                board.b.pieces[5] |= pos;
                file += 1;
            }
            else{
                int empty = FEN[i] - '0';
                file += empty;
            }
        }
        else if (struc == 1){
            if (FEN[i] == 'w'){
                // White to move
                board.turn = 'w';
            }
            else if (FEN[i] == 'b'){
                // Black to move
                board.turn = 'b';
            }
        }
        else if (struc == 2){
            if (FEN[i] == 'K'){
                board.castle[0] = 'K';
            }
            else if (FEN[i] == 'Q'){
                board.castle[1] = 'Q';
            }
            else if (FEN[i] == 'k'){
                board.castle[2] = 'k';
            }
            else if (FEN[i] == 'q'){
                board.castle[3] = 'q';
            }            
        }
        else if (struc == 3){
            if (FEN[i] != '-'){
                board.en_passant = (FEN[i] - 'a');
                board.en_passant += (FEN[i+1] - '1')*8;
                i += 1;
            }
        }
        else if (struc == 4){
            if (board.halfmove_clock > 0){
                board.halfmove_clock *= 10;
            }
            board.halfmove_clock += FEN[i] - '0';
        }
        else if (struc == 5){
            if (board.fullmove_number > 0){
                board.fullmove_number *= 10;
            }
            board.fullmove_number += FEN[i] - '0';
        }        
    }
    if (board.fullmove_number == 0){
        board.fullmove_number = 1;
    }

    return board;
}

int main(void){
    struct Board board;
    char Fen[] = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
    board = fillBoard(board,Fen);
    printBoard(board);
    return 0;
}