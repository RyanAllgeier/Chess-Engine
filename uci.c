#include "uci.h"
#include <stdio.h>
#include <string.h>
#include "board.h"
#include "movegen.h"
#include <stdbool.h>
#include <assert.h>
#include <stdlib.h>
#include <time.h>
#include "search.h"

void uciLoop(void){
    char line[10000];
    struct Board board = setup();
    srand(time(NULL));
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
                        word = strtok(NULL," ");
                    }   
                }
            }

        }
        else if (strncmp(line,"go",2) == 0){
            struct MoveList list;
            list.count = 0;
            allMoves(board,&list);
            node = 0;
            if (list.count == 0){
                printf("bestmove 0000\n");
                fflush(stdout);
            }
            else{
                struct Move move = findBestMove(board,4);
                char text[6];
                moveToText(move.start,move.end,text,move.promotion);
                printf("info string nodes %d\n",node);
                printf("bestmove ");
                printf("%s\n",text);
                fflush(stdout);
            }
        }
    }
}