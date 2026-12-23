#include "uci.h"
#include <stdio.h>
#include <string.h>
#include "board.h"
#include "movegen.h"
#include <stdbool.h>
#include <assert.h>

void uciLoop(void){
    char line[10000];
    struct Board board;
    while (fgets(line, sizeof(line), stdin) != NULL){
        line[strcspn(line,"\n")] = '\0';
        if (strcmp(line,"quit") == 0){
            break;
        }
        else if(strcmp(line,"isready") == 0){
            printf("readyok\n");
            fflush(stdout);
        }
        else if(strcmp(line,"uci") == 0) {
            printf("id name Chesster\n");
            printf("id author Ryan Allgeier\n");
            printf("uciok\n");
            fflush(stdout);
        }
        else if (strncmp(line,"position",8) == 0){
            char *word;
            board = setup();

            word = strtok(line, " ");
            word = strtok(NULL, " ");
            if ((word != NULL) && (strcmp(word,"startpos") == 0)){
                word = strtok(NULL, " ");
                if ((word != NULL) && (strcmp(word,"moves")) == 0){
                    word = strtok(NULL," ");
                    while (word != NULL){
                        struct MoveList list;
                        list.count = 0;
                        allMoves(board,&list);
                        struct Move move;
                        bool success = textToMove(word,&list,&move);
                        assert(success);
                        struct Board new_board = makeMove(board,move);
                        board = new_board;
                        printMove(move);
                        word = strtok(NULL," ");
                    }   
                }
            }

        }
    }
}