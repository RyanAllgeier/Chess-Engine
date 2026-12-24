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

            char *times;
            times = strtok(line," ");
            int wtime = 0;
            int btime = 0;
            int winc = 0;
            int binc = 0;
            int budget = 0;

            if (list.count == 0){
                printf("bestmove 0000\n");
                fflush(stdout);
            }
            else{
                while(times != NULL){
                    if (0 == strcmp(times,"wtime")){
                        times = strtok(NULL," ");
                        if (times != NULL){
                            wtime = atoi(times);
                        }
                    }
                    else if (0 == strcmp(times,"btime")){
                        times = strtok(NULL," ");
                        if (times != NULL){
                            btime = atoi(times);
                        }
                    }
                    else if (0 == strcmp(times,"winc")){
                        times = strtok(NULL," ");
                        if (times != NULL){
                            winc = atoi(times);
                        }
                    }
                    else if (0 == strcmp(times,"binc")){
                        times = strtok(NULL," ");
                        if (times != NULL){
                            binc = atoi(times);
                        }
                    }
                    times = strtok(NULL," ");
                }
                
                if (board.turn == 'w'){
                    budget = wtime / 20 + winc / 2;
                }
                else if (board.turn == 'b'){
                    budget = wtime / 20 + winc / 2;
                }
                if (budget == 0){
                    budget = 1000;
                }
                printf("budget %d\n",budget);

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